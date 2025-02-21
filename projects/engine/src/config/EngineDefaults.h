#pragma once

#include <string>

#include "../Logger.h"

constexpr i16_t       kDefaultWidth  = 800;
constexpr i16_t       kDefaultHeight = 600;
constexpr const char* kDefaultTitle  = "PLEngine Window";
constexpr i16_t       kDefaultFps    = 60;

constexpr const char* kDefaultLogPattern = "[%H:%M:%S %z] [%^%l%$] [thread %t] %v";
constexpr const char* kDefaultLogFile    = "logs/engine.log";
constexpr const char* kDefaultLogName    = "engine";

struct EngineWindowConfig {
  i16_t       windowWidth  = kDefaultWidth;
  i16_t       windowHeight = kDefaultHeight;
  std::string windowTitle  = kDefaultTitle;
  i16_t       fps          = kDefaultFps;
};
