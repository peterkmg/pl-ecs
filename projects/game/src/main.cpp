// #include <Logger.h>
#include <GameEngine.h>
#include <raylib.h>
#include <util/Logger.h>

#include "scenes/GameScene.h"
#include "systems/DrawSystem.h"
#include "systems/InputSystem.h"
#include "systems/MovementSystem.h"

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
      .RegisterComponent<ColorComponent>()
      .RegisterComponent<CameraComponent>()
      .RegisterComponent<MeshComponent>()
      .FinishRegistration();
}

auto RegisterSystems() {
  return SystemRegistry::BeginRegistration()
      .RegisterSystem<InputSystem>()
      .RegisterSystem<MovementSystem3D>()
      .RegisterSystem<DrawSystem3D>()  // Last for rendering
      .FinishRegistration();
}

struct A {};
struct B : A {};

i32_t main() {
  // Configure logger first...

  auto& engine = GameEngine::Get();

  engine.AddScene<GameScene>(RegisterComponents(), RegisterSystems());

  InitWindow(INIT_WIDTH, INIT_HEIGHT, TITLE);
  SetTargetFPS(INIT_FPS_LIMIT);

  while (!WindowShouldClose()) {
    engine.Update();
    engine.Render();
  }

  CloseWindow();

  return 0;
}
