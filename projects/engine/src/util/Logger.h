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

  EAPI static Log& Get();

  EAPI void Error(std::string_view a_msg);
  EAPI void Warn(std::string_view a_msg);
  EAPI void Info(std::string_view a_msg);
  EAPI void Debug(std::string_view a_msg);
  EAPI void Trace(std::string_view a_msg);
  EAPI void Critical(std::string_view a_msg);
};
