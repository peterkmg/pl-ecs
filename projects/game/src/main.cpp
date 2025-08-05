// #include <Logger.h>
#include <GameEngine.h>
#include <util/Logger.h>

#include "Components.h"
#include "scenes/GameScene.h"
#include "systems/BunnySystem.h"
#include "systems/ClearSystem.h"
#include "systems/DrawSystem.h"
#include "systems/InputSystem.h"
#include "systems/MovementSystem.h"

// TODO(pk): Move to config
constexpr i16_t INIT_WIDTH  = 1280;
constexpr i16_t INIT_HEIGHT = 720;
// constexpr i16_t INIT_FPS_LIMIT = 60;

constexpr const char* TITLE = "PLGame";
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
      .RegisterSystem<InputSystem>()
      .RegisterSystem<MovementSystem2D>()
      // .RegisterSystem<MovementSystem3D>()
      .RegisterSystem<BunnySystem>()
      .RegisterSystem<ClearSystem>()
      .RegisterSystem<DrawSystem2D>()  // Last for rendering
      // .RegisterSystem<DrawSystem3D>()  // Last for rendering
      .FinishRegistration();
}

i32_t main() {
  auto& engine = GameEngine::Get();

  engine.AddScene<GameScene>(RegisterComponents(), RegisterSystems(), 5000, 10000);

  InitWindow(INIT_WIDTH, INIT_HEIGHT, TITLE);
  // SetTargetFPS(INIT_FPS_LIMIT);

  // switch to first scene
  engine.SwitchScene<GameScene>();
  // DisableCursor();
  while (!WindowShouldClose()) {
    engine.Update();
    engine.Render();
  }

  CloseWindow();

  return 0;
}
