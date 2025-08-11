#include <boost/ut.hpp>

#include "BenchmarkUtils.h"

using namespace boost::ut;

const suite performance_benchmarks = [] {
  "Component Access Performance"_test = [] {
    TestSection section("COMPONENT ACCESS BENCHMARKS");

    const std::vector<size_t> entityCounts = {1000, 10000, 100000, 1000000, 10000000};
    // fewer iterations for larger counts
    const std::vector<size_t> iterations = {50, 50, 50, 10, 5};

    TestSection::PrintSubsection("Testing component retrieval performance");

    TableFormatter formatter({TableFormatter::Column("Entities", 12),
                              TableFormatter::Column("Time (ms)", 12, false),
                              TableFormatter::Column("Per Entity (ns)", 15, false),
                              TableFormatter::Column("Ops/sec", 15, false)});

    formatter.PrintHeader();

    for (size_t i = 0; i < entityCounts.size(); ++i) {
      size_t entityCount = entityCounts[i];
      size_t iterCount   = iterations[i];

      auto   result      = BenchmarkComponentAccess(entityCount, iterCount);
      double opsPerSec   = static_cast<double>(entityCount) / (result.averageMs / 1000.0);
      double perEntityNs = (result.averageMs * 1000000.0) / static_cast<double>(entityCount);

      formatter.PrintRow(entityCount, result.averageMs, perEntityNs, opsPerSec);

      expect(result.averageMs > 0.0) << "Component access should take measurable time";
    }

    expect(true) << "Component access benchmarks completed";
  };

  "Query Performance"_test = [] {
    TestSection section("QUERY PERFORMANCE BENCHMARKS");

    const std::vector<size_t> entityCounts       = {1000, 10000, 100000, 1000000, 10000000};
    const std::vector<size_t> baselineIterations = {50, 50, 50, 10, 5};  // for component access
    const std::vector<size_t> queryIterations    = {10, 10, 10, 5, 3};   // for queries

    // baseline - component retrieval without query
    TestSection::PrintSubsection("Baseline - Direct Component Access");

    TableFormatter baselineFormatter({TableFormatter::Column("Entities", 12),
                                      TableFormatter::Column("Time (ms)", 12, false),
                                      TableFormatter::Column("Per Entity (ns)", 15, false)});

    baselineFormatter.PrintHeader();

    std::vector<double> baselineTimes;
    for (size_t i = 0; i < entityCounts.size(); ++i) {
      size_t entityCount = entityCounts[i];
      size_t iterCount   = baselineIterations[i];

      auto result = BenchmarkComponentAccess(entityCount, iterCount);
      baselineTimes.push_back(result.averageMs);

      double perEntityNs = (result.averageMs * 1000000.0) / static_cast<double>(entityCount);

      baselineFormatter.PrintRow(entityCount, result.averageMs, perEntityNs);
    }

    // query methods comparison
    TestSection::PrintSubsection("Detailed Query Method Performance Comparison");

    TableFormatter comparisonFormatter({TableFormatter::Column("Entities", 10),
                                        TableFormatter::Column("Method", 10),
                                        TableFormatter::Column("Time (ms)", 12, false),
                                        TableFormatter::Column("Per Ent (ns)", 14, false),
                                        TableFormatter::Column("vs Baseline", 12, false)});

    comparisonFormatter.PrintHeader();

    for (size_t i = 0; i < entityCounts.size(); ++i) {
      size_t entityCount         = entityCounts[i];
      size_t iterCount           = queryIterations[i];
      double baseline            = baselineTimes[i];
      double baselinePerEntityNs = (baseline * 1000000.0) / static_cast<double>(entityCount);

      auto manualResult = BenchmarkForEachQuery(entityCount, iterCount);
      auto parResult    = BenchmarkParallelQuery(entityCount, iterCount);
      auto viewsResult  = BenchmarkViewsQuery(entityCount, iterCount);

      // calculate per-entity times
      double manualPerEntityNs =
          (manualResult.averageMs * 1000000.0) / static_cast<double>(entityCount);
      double parPerEntityNs = (parResult.averageMs * 1000000.0) / static_cast<double>(entityCount);
      double viewsPerEntityNs =
          (viewsResult.averageMs * 1000000.0) / static_cast<double>(entityCount);

      // print detailed results for each method
      std::string entityStr        = std::to_string(entityCount);
      std::string baselineRatioStr = std::to_string(manualResult.averageMs / baseline) + "x";
      std::string parRatioStr      = std::to_string(parResult.averageMs / baseline) + "x";
      std::string viewsRatioStr    = std::to_string(viewsResult.averageMs / baseline) + "x";

      comparisonFormatter.PrintRow(entityStr, "Sequential", manualResult.averageMs,
                                   manualPerEntityNs, baselineRatioStr);
      comparisonFormatter.PrintRow("", "Parallel", parResult.averageMs, parPerEntityNs,
                                   parRatioStr);
      comparisonFormatter.PrintRow("", "Views", viewsResult.averageMs, viewsPerEntityNs,
                                   viewsRatioStr);
      comparisonFormatter.PrintRow("", "Baseline", baseline, baselinePerEntityNs, "1.00x");

      if (i < entityCounts.size() - 1) { Log::Info(std::string(70, '.')); }

      expect(manualResult.averageMs >= 0.0) << "ForEach query should complete successfully";
      expect(parResult.averageMs >= 0.0) << "Parallel query should complete successfully";
      expect(viewsResult.averageMs >= 0.0) << "Views query should complete successfully";
    }

    expect(true) << "Query performance benchmarks completed";
  };

  "System Execution Performance"_test = [] {
    TestSection section("SYSTEM EXECUTION BENCHMARKS");

    const std::vector<size_t> entityCounts = {1000, 10000, 100000, 1000000, 10000000};
    // fewer iterations for larger counts
    const std::vector<size_t> iterations = {20, 20, 20, 5, 3};

    TestSection::PrintSubsection("Testing system execution performance");

    TableFormatter systemFormatter({TableFormatter::Column("Entities", 12),
                                    TableFormatter::Column("Time (ms)", 12, false),
                                    TableFormatter::Column("Per Entity (ns)", 15, false),
                                    TableFormatter::Column("Entities/ms", 15, false)});

    systemFormatter.PrintHeader();

    for (size_t i = 0; i < entityCounts.size(); ++i) {
      size_t entityCount = entityCounts[i];
      size_t iterCount   = iterations[i];

      auto   result        = BenchmarkSystemExecution(entityCount, iterCount);
      double entitiesPerMs = static_cast<double>(entityCount) / result.averageMs;
      double perEntityNs   = (result.averageMs * 1000000.0) / static_cast<double>(entityCount);

      systemFormatter.PrintRow(entityCount, result.averageMs, perEntityNs, entitiesPerMs);

      expect(result.averageMs > 0.0) << "System execution should take measurable time";
    }

    expect(true) << "System execution benchmarks completed";
  };

  "Entity Lifecycle Performance"_test = [] {
    TestSection section("ENTITY LIFECYCLE BENCHMARKS");

    const std::vector<size_t> entityCounts = {1000, 10000, 100000, 1000000};
    const std::vector<size_t> iterations   = {10, 10, 10, 3};

    TestSection::PrintSubsection("Testing entity creation and destruction performance");

    TableFormatter lifecycleFormatter({TableFormatter::Column("Entities", 12),
                                       TableFormatter::Column("Create (ms)", 12, false),
                                       TableFormatter::Column("Create (ns/ent)", 15, false),
                                       TableFormatter::Column("Destroy (ms)", 12, false),
                                       TableFormatter::Column("Destroy (ns/ent)", 15, false)});

    lifecycleFormatter.PrintHeader();

    for (size_t i = 0; i < entityCounts.size(); ++i) {
      size_t entityCount = entityCounts[i];
      size_t iterCount   = iterations[i];

      auto createResult  = BenchmarkEntityCreation(entityCount, iterCount);
      auto destroyResult = BenchmarkEntityDestruction(entityCount, iterCount);

      double createPerEntityNs =
          (createResult.averageMs * 1000000.0) / static_cast<double>(entityCount);
      double destroyPerEntityNs =
          (destroyResult.averageMs * 1000000.0) / static_cast<double>(entityCount);

      lifecycleFormatter.PrintRow(entityCount, createResult.averageMs, createPerEntityNs,
                                  destroyResult.averageMs, destroyPerEntityNs);

      expect(createResult.averageMs > 0.0) << "Entity creation should take measurable time";
      expect(destroyResult.averageMs > 0.0) << "Entity destruction should take measurable time";
    }

    expect(true) << "Entity lifecycle benchmarks completed";
  };

  "Memory Access Performance"_test = [] {
    TestSection section("MEMORY ACCESS BENCHMARKS");

    const std::vector<size_t> entityCounts = {1000, 10000, 100000, 1000000};
    const std::vector<size_t> iterations   = {50, 50, 50, 10};

    TestSection::PrintSubsection("Testing memory access patterns performance");

    TableFormatter memoryFormatter({TableFormatter::Column("Entities", 12),
                                    TableFormatter::Column("Sequential (ms)", 15, false),
                                    TableFormatter::Column("Seq (ns/ent)", 15, false),
                                    TableFormatter::Column("Random (ms)", 15, false),
                                    TableFormatter::Column("Rand (ns/ent)", 15, false)});

    memoryFormatter.PrintHeader();

    for (size_t i = 0; i < entityCounts.size(); ++i) {
      size_t entityCount = entityCounts[i];
      size_t iterCount   = iterations[i];

      auto seqResult  = BenchmarkSequentialAccess(entityCount, iterCount);
      auto randResult = BenchmarkRandomAccess(entityCount, iterCount);

      double seqPerEntityNs = (seqResult.averageMs * 1000000.0) / static_cast<double>(entityCount);
      double randPerEntityNs =
          (randResult.averageMs * 1000000.0) / static_cast<double>(entityCount);

      memoryFormatter.PrintRow(entityCount, seqResult.averageMs, seqPerEntityNs,
                               randResult.averageMs, randPerEntityNs);

      expect(seqResult.averageMs > 0.0) << "Sequential access should take measurable time";
      expect(randResult.averageMs > 0.0) << "Random access should take measurable time";
    }

    expect(true) << "Memory access benchmarks completed";
  };
};
