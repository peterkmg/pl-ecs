#pragma once

#include <fmt/core.h>
#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <memory>
#include <string_view>

constexpr const char* kDefaultLogPattern = "[%H:%M:%S] [%^%l%$] %v";
constexpr const char* kDefaultLogFile    = "logs/pl-ecs.log";
constexpr const char* kDefaultLogName    = "pl-ecs";

enum class LogLevel : u8_t { TRACE, DEBUG, INFO, WARN, ERROR, OFF };

constexpr spdlog::level::level_enum kDefaultLogLevel = spdlog::level::warn;

#ifdef PL_LOGLEVEL_TRACE
constexpr spdlog::level::level_enum kCompileTimeLogLevel = spdlog::level::trace;
#elif defined(PL_LOGLEVEL_DEBUG)
constexpr spdlog::level::level_enum kCompileTimeLogLevel = spdlog::level::debug;
#elif defined(PL_LOGLEVEL_INFO)
constexpr spdlog::level::level_enum kCompileTimeLogLevel = spdlog::level::info;
#elif defined(PL_LOGLEVEL_WARN)
constexpr spdlog::level::level_enum kCompileTimeLogLevel = spdlog::level::warn;
#elif defined(PL_LOGLEVEL_ERROR)
constexpr spdlog::level::level_enum kCompileTimeLogLevel = spdlog::level::err;
#elif defined(PL_LOGLEVEL_OFF)
constexpr spdlog::level::level_enum kCompileTimeLogLevel = spdlog::level::off;
#else
constexpr spdlog::level::level_enum kCompileTimeLogLevel = kDefaultLogLevel;
#endif

class Log : public spdlog::logger {
  Log()
      : spdlog::logger(kDefaultLogName, spdlog::sinks_init_list{
                                            std::make_shared<spdlog::sinks::stdout_color_sink_mt>(),
                                            std::make_shared<spdlog::sinks::basic_file_sink_mt>(
                                                kDefaultLogFile, true)}) {
    set_pattern(kDefaultLogPattern);
    set_level(kCompileTimeLogLevel);
  }

  static Log& Get() {
    static Log instance;
    return instance;
  }

 public:
  // Template versions that do formatting with fmt::format first, then pass to spdlog
  template <typename... Args>
  static void Trace(fmt::format_string<Args...> a_str, Args&&... args) {
    if constexpr (sizeof...(args) > 0) {
      Get().trace(fmt::format(a_str, std::forward<Args>(args)...));
    } else {
      Get().trace(a_str);
    }
  }

  template <typename... Args>
  static void Debug(fmt::format_string<Args...> a_str, Args&&... args) {
    if constexpr (sizeof...(args) > 0) {
      Get().debug(fmt::format(a_str, std::forward<Args>(args)...));
    } else {
      Get().debug(a_str);
    }
  }

  template <typename... Args>
  static void Info(fmt::format_string<Args...> a_str, Args&&... args) {
    if constexpr (sizeof...(args) > 0) {
      Get().info(fmt::format(a_str, std::forward<Args>(args)...));
    } else {
      Get().info(a_str);
    }
  }

  template <typename... Args>
  static void Warn(fmt::format_string<Args...> a_str, Args&&... args) {
    if constexpr (sizeof...(args) > 0) {
      Get().warn(fmt::format(a_str, std::forward<Args>(args)...));
    } else {
      Get().warn(a_str);
    }
  }

  template <typename... Args>
  static void Error(fmt::format_string<Args...> a_str, Args&&... args) {
    if constexpr (sizeof...(args) > 0) {
      Get().error(fmt::format(a_str, std::forward<Args>(args)...));
    } else {
      Get().error(a_str);
    }
  }

  template <typename... Args>
  static void Critical(fmt::format_string<Args...> a_str, Args&&... args) {
    if constexpr (sizeof...(args) > 0) {
      Get().critical(fmt::format(a_str, std::forward<Args>(args)...));
    } else {
      Get().critical(a_str);
    }
  }

  // runtime string versions for cases where format is constructed at runtime
  static void Trace(std::string_view a_msg) { Get().trace(a_msg); }
  static void Debug(std::string_view a_msg) { Get().debug(a_msg); }
  static void Info(std::string_view a_msg) { Get().info(a_msg); }
  static void Warn(std::string_view a_msg) { Get().warn(a_msg); }
  static void Error(std::string_view a_msg) { Get().error(a_msg); }
  static void Critical(std::string_view a_msg) { Get().critical(a_msg); }

  static spdlog::level::level_enum GetLogLevel() { return Get().level(); }
  static void SetLogLevel(spdlog::level::level_enum a_level) { Get().set_level(a_level); }
};
