#pragma once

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

  void Error(std::string_view a_msg);
  void Warn(std::string_view a_msg);
  void Info(std::string_view a_msg);
  void Debug(std::string_view a_msg);
  void Trace(std::string_view a_msg);
  void Critical(std::string_view a_msg);
};
