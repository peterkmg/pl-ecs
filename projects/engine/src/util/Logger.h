#pragma once

#include <fmt/core.h>

#include <memory>
#include <string_view>

enum class LogLevel : u8_t { TRACE, DEBUG, INFO, WARN, ERROR };

class Log {
  class Logger;

  Log();

  std::unique_ptr<Logger> m_logger;

 public:
  Log(const Log&)            = delete;
  Log(Log&&)                 = delete;
  Log& operator=(const Log&) = delete;
  Log& operator=(Log&&)      = delete;
  ~Log()                     = default;

  static Log& Get();

  static void Error(std::string_view a_msg) { Get().LogError(a_msg); }
  static void Warn(std::string_view a_msg) { Get().LogWarn(a_msg); }
  static void Info(std::string_view a_msg) { Get().LogInfo(a_msg); }
  static void Debug(std::string_view a_msg) { Get().LogDebug(a_msg); }
  static void Trace(std::string_view a_msg) { Get().LogTrace(a_msg); }
  static void Critical(std::string_view a_msg) { Get().LogCritical(a_msg); }

  template <typename... Args>
  static void Error(fmt::format_string<Args...> fmt, Args&&... args) {
    Get().LogError(fmt::format(fmt, std::forward<Args>(args)...));
  }

  template <typename... Args>
  static void Warn(fmt::format_string<Args...> fmt, Args&&... args) {
    Get().LogWarn(fmt::format(fmt, std::forward<Args>(args)...));
  }

  template <typename... Args>
  static void Info(fmt::format_string<Args...> fmt, Args&&... args) {
    Get().LogInfo(fmt::format(fmt, std::forward<Args>(args)...));
  }

  template <typename... Args>
  static void Debug(fmt::format_string<Args...> fmt, Args&&... args) {
    Get().LogDebug(fmt::format(fmt, std::forward<Args>(args)...));
  }

  template <typename... Args>
  static void Trace(fmt::format_string<Args...> fmt, Args&&... args) {
    Get().LogTrace(fmt::format(fmt, std::forward<Args>(args)...));
  }

  template <typename... Args>
  static void Critical(fmt::format_string<Args...> fmt, Args&&... args) {
    Get().LogCritical(fmt::format(fmt, std::forward<Args>(args)...));
  }

 private:
  void LogError(std::string_view a_msg);
  void LogWarn(std::string_view a_msg);
  void LogInfo(std::string_view a_msg);
  void LogDebug(std::string_view a_msg);
  void LogTrace(std::string_view a_msg);
  void LogCritical(std::string_view a_msg);
};
