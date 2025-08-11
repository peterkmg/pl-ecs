#include <Engine.h>
#include <raylib.h>
#include <util/Logger.h>

#include "Components.h"
#include "scenes/GameScene.h"
#include "systems/BunnySystem.h"
#include "systems/DrawSystem.h"
#include "systems/InputSystem.h"
#include "systems/MovementSystem.h"

// TODO(pk): Move to config
constexpr i16_t INIT_WIDTH  = 900;
constexpr i16_t INIT_HEIGHT = 600;

constexpr const char* TITLE = "PL-ecs";
// constexpr const char* LOG_NAME    = "pl-log";
// constexpr const char* LOG_FILE    = "logs/pl.log";
// constexpr const char* LOG_PATTERN = "[%H:%M:%S %z] [%^%l%$] [thread %t] %v";

// constexpr LogLevel LOG_LEVEL = LogLevel::TRACE;

auto RegisterComponents() {
  return ComponentRegistry::BeginRegistration()
      .RegisterComponent<CPosition2D>()
      // .RegisterComponent<CPosition3D>()
      .RegisterComponent<CVelocity2D>()
      // .RegisterComponent<CVelocity3D>()
      .RegisterComponent<CColor>()
      // .RegisterComponent<CCamera3D>()
      .RegisterComponent<CTexture2D>()
      // .RegisterComponent<CMesh>()
      .FinishRegistration();
}

auto RegisterSystems() {
  return SystemRegistry::BeginRegistration()
      .RegisterSystem<MovementSystem2D>()
      .RegisterSystem<InputSystem>()
      // .RegisterSystem<MovementSystem3D>()
      .RegisterSystem<BunnySystem>()
      .RegisterSystem<DrawSystem2D>()
      // .RegisterSystem<DrawSystem3D>()
      .FinishRegistration();
}

i32_t main() {
  InitWindow(INIT_WIDTH, INIT_HEIGHT, TITLE);
  Log::SetLogLevel(spdlog::level::trace);

  auto& engine = Engine::Get();
  Log::Trace("Engine acquired");

  auto scene = engine.AddScene<GameScene>();
  Log::Trace("Scene added");

  SetTargetFPS(144);

  scene->CreateWorld(RegisterComponents(), RegisterSystems(), 100000, 5000, 100000, 5000);
  Log::Trace("World created");

  // switch to first scene
  engine.SwitchScene<GameScene>();
  Log::Trace("Scene switched");

  // DisableCursor();
  while (!WindowShouldClose()) { engine.Update(); }

  CloseWindow();
  Log::Trace("Game end");

  return 0;
}
