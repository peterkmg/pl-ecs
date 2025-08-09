#include "Logger.h"

#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <memory>

#include "config/EngineDefaults.h"

struct LogConfig {
  std::string logName    = kDefaultLogName;
  std::string logFile    = kDefaultLogFile;
  std::string logPattern = kDefaultLogPattern;
  LogLevel    logLevel   = LogLevel::TRACE;
};

class Log::Logger : public spdlog::logger {
 public:
  explicit Logger(const LogConfig& a_cfg)
      : spdlog::logger(a_cfg.logName,
                       spdlog::sinks_init_list{
                           std::make_unique<spdlog::sinks::stdout_color_sink_mt>(),
                           std::make_unique<spdlog::sinks::basic_file_sink_mt>(a_cfg.logFile, true)}) {
    auto formatter =
        std::make_unique<spdlog::pattern_formatter>(a_cfg.logPattern, spdlog::pattern_time_type::local);

    set_formatter(std::move(formatter));

    switch (a_cfg.logLevel) {
      case LogLevel::TRACE: set_level(spdlog::level::trace); break;
      case LogLevel::DEBUG: set_level(spdlog::level::debug); break;
      case LogLevel::INFO : set_level(spdlog::level::info); break;
      case LogLevel::WARN : set_level(spdlog::level::warn); break;
      case LogLevel::ERROR: set_level(spdlog::level::err); break;
    }
  }
};

// TODO(pk): GameEngine is no longer a singleton, find other way to pass config at construction
Log::Log() : m_logger(std::make_unique<Logger>(LogConfig{})) {};

Log& Log::Get() {
  static Log instance;
  return instance;
}

void Log::LogError(std::string_view a_msg) { m_logger->error(a_msg); }
void Log::LogWarn(std::string_view a_msg) { m_logger->warn(a_msg); }
void Log::LogInfo(std::string_view a_msg) { m_logger->info(a_msg); }
void Log::LogDebug(std::string_view a_msg) { m_logger->debug(a_msg); }
void Log::LogTrace(std::string_view a_msg) { m_logger->trace(a_msg); }
void Log::LogCritical(std::string_view a_msg) {
  m_logger->critical(a_msg);
  throw std::runtime_error(std::string(a_msg));
}
