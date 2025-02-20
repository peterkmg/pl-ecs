#include <GameEngine.h>
#include <Logger.h>

constexpr i16_t INIT_WIDTH     = 1280;
constexpr i16_t INIT_HEIGHT    = 720;
constexpr i16_t INIT_FPS_LIMIT = 60;

constexpr const char* TITLE       = "Promise Land";
constexpr const char* LOG_NAME    = "pl-log";
constexpr const char* LOG_FILE    = "logs/pl.log";
constexpr const char* LOG_PATTERN = "[%H:%M:%S %z] [%^%l%$] [thread %t] %v";

constexpr LogLevel LOG_LEVEL = LogLevel::TRACE;

i32_t main() {
  auto* engine = GameEngine::Get();

  engine->Initialize(
      {.windowWidth = INIT_WIDTH, .windowHeight = INIT_HEIGHT, .windowTitle = TITLE, .fps = INIT_FPS_LIMIT},
      {.logName = LOG_NAME, .logFile = LOG_FILE, .logPattern = LOG_PATTERN, .logLevel = LOG_LEVEL}
  );

  auto* log = Log::Get();

  log->Trace("Engine Initialized.");

  {}

  engine->Run();
  return 0;
}
