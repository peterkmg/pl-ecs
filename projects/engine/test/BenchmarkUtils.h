#pragma once

#include <algorithm>
#include <boost/ut.hpp>
#include <chrono>
#include <iomanip>
#include <numeric>
#include <sstream>
#include <vector>

#include "System.h"
#include "TestComponents.h"
#include "World.h"
#include "util/Logger.h"

// Table formatting utilities
class TableFormatter {
 public:
  struct Column {
   private:
    std::string header_;
    size_t      width_;
    bool        alignLeft_;

   public:
    Column(std::string headerText, size_t columnWidth, bool leftAlign = true)
        : header_(std::move(headerText)), width_(columnWidth), alignLeft_(leftAlign) {}

    [[nodiscard]] const std::string& GetHeader() const { return header_; }
    [[nodiscard]] size_t             GetWidth() const { return width_; }
    [[nodiscard]] bool               IsAlignLeft() const { return alignLeft_; }
  };

 private:
  std::vector<Column> m_columns;
  std::stringstream   m_buffer;

 public:
  explicit TableFormatter(std::vector<Column> columns) : m_columns(std::move(columns)) {}

  void PrintHeader() {
    std::stringstream line;
    for (size_t i = 0; i < m_columns.size(); ++i) {
      const auto& col = m_columns[i];
      if (col.IsAlignLeft()) {
        line << std::left << std::setw(static_cast<int>(col.GetWidth())) << col.GetHeader();
      } else {
        line << std::right << std::setw(static_cast<int>(col.GetWidth())) << col.GetHeader();
      }
      if (i < m_columns.size() - 1) { line << " "; }
    }
    Log::Info(line.str());

    // Print separator
    size_t totalWidth = 0;
    for (const auto& col : m_columns) { totalWidth += col.GetWidth(); }
    totalWidth += m_columns.size() - 1;  // spaces between columns
    Log::Info(std::string(totalWidth, '-'));
  }

  template <typename... Args>
  void PrintRow(Args&&... args) {
    std::vector<std::string> values = {ConvertToString(std::forward<Args>(args))...};

    std::stringstream line;
    for (size_t i = 0; i < m_columns.size() && i < values.size(); ++i) {
      const auto& col = m_columns[i];
      if (col.IsAlignLeft()) {
        line << std::left << std::setw(static_cast<int>(col.GetWidth())) << values[i];
      } else {
        line << std::right << std::setw(static_cast<int>(col.GetWidth())) << values[i];
      }
      if (i < m_columns.size() - 1) { line << " "; }
    }
    Log::Info(line.str());
  }

 private:
  template <typename T>
  std::string ConvertToString(const T& value) {
    std::stringstream stream;
    if constexpr (std::is_floating_point_v<std::decay_t<T>>) {
      stream << std::fixed << std::setprecision(3) << value;
    } else {
      stream << value;
    }
    return stream.str();
  }
};

// Test section utilities
class TestSection {
 public:
  explicit TestSection(const std::string& title) {
    Log::Info("");
    Log::Info("=== " + title + " ===");
  }

  static void PrintSubsection(const std::string& title) {
    Log::Info("");
    Log::Info(title + ":");
  }
};

class BenchmarkTimer {
 private:
  std::vector<double>                            m_measurements;
  std::chrono::high_resolution_clock::time_point m_startTime;

 public:
  void StartMeasurement() { m_startTime = std::chrono::high_resolution_clock::now(); }

  void StopMeasurement() {
    auto endTime  = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - m_startTime);
    m_measurements.push_back(static_cast<double>(duration.count()) /
                             1000.0);  // Convert to milliseconds
  }

  [[nodiscard]] double GetAverageMs() const {
    if (m_measurements.empty()) { return 0.0; }
    double sum = std::accumulate(m_measurements.begin(), m_measurements.end(), 0.0);
    return sum / static_cast<double>(m_measurements.size());
  }

  [[nodiscard]] double GetMinMs() const {
    if (m_measurements.empty()) { return 0.0; }
    return *std::ranges::min_element(m_measurements);
  }

  [[nodiscard]] double GetMaxMs() const {
    if (m_measurements.empty()) { return 0.0; }
    return *std::ranges::max_element(m_measurements);
  }

  [[nodiscard]] size_t GetSampleCount() const { return m_measurements.size(); }

  void ClearMeasurements() { m_measurements.clear(); }
};

struct BenchmarkResult {
  std::string testName;
  double      averageMs;
  double      minMs;
  double      maxMs;
  size_t      entityCount;
  size_t      iterations;
  double      theoreticalFps;
};

void PrintBenchmarkResult(const BenchmarkResult& a_result);

BenchmarkResult BenchmarkComponentAccess(size_t a_entityCount, size_t a_iterations = 50);
BenchmarkResult BenchmarkForEachQuery(size_t a_entityCount, size_t a_iterations = 50);
BenchmarkResult BenchmarkParallelQuery(size_t a_entityCount, size_t a_iterations = 50);
BenchmarkResult BenchmarkViewsQuery(size_t a_entityCount, size_t a_iterations = 50);
BenchmarkResult BenchmarkSystemExecution(size_t a_entityCount, size_t a_iterations = 50);
BenchmarkResult BenchmarkEntityCreation(size_t a_entityCount, size_t a_iterations = 50);
BenchmarkResult BenchmarkEntityDestruction(size_t a_entityCount, size_t a_iterations = 50);
BenchmarkResult BenchmarkSequentialAccess(size_t a_entityCount, size_t a_iterations = 50);
BenchmarkResult BenchmarkRandomAccess(size_t a_entityCount, size_t a_iterations = 50);

class BenchmarkTestSystem : public System {
 public:
  void RegisterInterests(World& a_world) override {
    a_world.RegisterForRunPhase(RunPhase::UPDATE, [](World& a_world) {
      a_world.Query<CPosition2D, CVelocity2D>().ForEach(
          [](size_t /*a_entityId*/, CPosition2D& a_position, CVelocity2D& a_velocity) {
            a_position.x += a_velocity.x;
            a_position.y += a_velocity.y;
          });
    });

    a_world.RegisterForRunPhase(RunPhase::RENDER, [](World& a_world) {
      a_world.Query<CTexture2D, CPosition2D, CColor>().ForEach(
          [](size_t /*entityId*/, CTexture2D& /*tex*/, CPosition2D& position, CColor& color) {
            // Simulate rendering workload
            volatile float   xPos = position.x;
            volatile float   yPos = position.y;
            volatile uint8_t red  = color.r;
            (void)xPos;
            (void)yPos;
            (void)red;
          });
    });
  }
};
