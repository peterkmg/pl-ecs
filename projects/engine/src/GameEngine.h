#pragma once

#include "Defaults.h"
#include "Logger.h"

struct EngineWindowConfig {
  i16_t       windowWidth  = kDefaultWidth;
  i16_t       windowHeight = kDefaultHeight;
  std::string windowTitle  = kDefaultTitle;
  i16_t       fps          = kDefaultFps;
};

struct EngineLogConfig {
  std::string logName    = kDefaultLogName;
  std::string logFile    = kDefaultLogFile;
  std::string logPattern = kDefaultLogPattern;
  LogLevel    logLevel   = LogLevel::TRACE;
};

class GameEngine {
  GameEngine() = default;

  bool               m_isInitialized = false;
  EngineLogConfig    m_logConfig;
  EngineWindowConfig m_winConfig;

 public:
  GameEngine(const GameEngine&)            = delete;
  GameEngine(GameEngine&&)                 = delete;
  GameEngine& operator=(const GameEngine&) = delete;
  GameEngine& operator=(GameEngine&&)      = delete;
  ~GameEngine()                            = default;

  static GameEngine* Get();

  EngineWindowConfig& GetWindowConfig() { return m_winConfig; }
  EngineLogConfig&    GetLogConfig() { return m_logConfig; }

  void Initialize(const EngineWindowConfig& a_winConfig, const EngineLogConfig& a_logConfig);
  void Run();
};
