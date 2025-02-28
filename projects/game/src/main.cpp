// #include <Logger.h>
#include <GameEngine.h>
#include <raylib.h>
#include <util/Logger.h>

#include <typeindex>
#include <typeinfo>

#include "systems/InputSystem.h"
#include "systems/MovementSystem.h"
#include "systems/RenderSystem.h"

// TODO(pk): Move to config
constexpr i16_t INIT_WIDTH     = 1280;
constexpr i16_t INIT_HEIGHT    = 720;
constexpr i16_t INIT_FPS_LIMIT = 60;

constexpr const char* TITLE       = "Promise Land";
constexpr const char* LOG_NAME    = "pl-log";
constexpr const char* LOG_FILE    = "logs/pl.log";
constexpr const char* LOG_PATTERN = "[%H:%M:%S %z] [%^%l%$] [thread %t] %v";

// constexpr LogLevel LOG_LEVEL = LogLevel::TRACE;

auto RegisterComponents() {
  return ComponentRegistry::BeginRegistration()
      .RegisterComponent<Position3D>()
      .RegisterComponent<Velocity3D>()
      .FinishRegistration();
}

auto RegisterSystems() {
  return SystemRegistry::BeginRegistration()
      .RegisterSystem<InputSystem>()
      .RegisterSystem<MovementSystem3D>()
      .RegisterSystem<RenderSystem>()  // Last for rendering
      .FinishRegistration();
}

i32_t main() {
  auto engineComponents = RegisterComponents();
  auto engineSystems    = RegisterSystems();

  GameEngine engine(engineComponents, engineSystems, 1000, 200);  // initial
  // auto*      log = Log::Get();

  // log.Trace("Engine Initialized.");
  auto& entityManager = engine.GetEntityManager();
  entityManager.CreateEntity(Position3D{.x = 1.0F, .y = 2.0F, .z = 3.0F},
                             Velocity3D{.x = 0.1F, .y = 0.2F, .z = 0.3F});

  InitWindow(INIT_WIDTH, INIT_HEIGHT, TITLE);
  SetTargetFPS(INIT_FPS_LIMIT);

  while (!WindowShouldClose()) {
    engine.Update();
    engine.Render();
  }

  CloseWindow();

  return 0;
}
