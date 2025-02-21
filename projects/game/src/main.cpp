// #include <GameEngine.h>
#include <ComponentRegistry.h>
#include <GameEngine.h>
#include <Logger.h>
#include <SystemRegistry.h>

#include "systems/MovementSystem.h"

// TODO(pk): Move to config
constexpr i16_t INIT_WIDTH     = 1280;
constexpr i16_t INIT_HEIGHT    = 720;
constexpr i16_t INIT_FPS_LIMIT = 60;

constexpr const char* TITLE       = "Promise Land";
constexpr const char* LOG_NAME    = "pl-log";
constexpr const char* LOG_FILE    = "logs/pl.log";
constexpr const char* LOG_PATTERN = "[%H:%M:%S %z] [%^%l%$] [thread %t] %v";

constexpr LogLevel LOG_LEVEL = LogLevel::TRACE;

i32_t main() {
  auto engineComponents = ComponentRegistry::BeginRegistration()
                              .RegisterComponent<Position2D>()
                              .RegisterComponent<Position3D>()
                              .RegisterComponent<Velocity2D>()
                              .RegisterComponent<Velocity3D>()
                              .FinishRegistration();

  auto engineSystems = SystemRegistry::BeginRegistration(engineComponents)
                           .registerSystem<MovementSystem3D>()
                           .finishRegistration();

  GameEngine engine(engineComponents, engineSystems);
  // auto* log = Log::Get();

  // log->Trace("Engine Initialized.");

  {}

  // engine->Run();
  return 0;
}
