#include <Engine.h>
#include <util/Logger.h>

#include "Components.h"
#include "scenes/GameScene.h"
#include "systems/BunnySystem.h"
#include "systems/DrawSystem.h"
#include "systems/InputSystem.h"
#include "systems/MovementSystem.h"

// TODO(pk): Move to config
constexpr i16_t INIT_WIDTH  = 1280;
constexpr i16_t INIT_HEIGHT = 720;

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
  Log::Trace("Game start");

  // Debug: construct a World directly to isolate crash location
  // {
  //   Log::Trace("Debug: constructing test World directly");
  //   World testWorld(tag_list<CPosition2D, CVelocity2D, CColor, CTexture2D>,
  //                   tag_list<MovementSystem2D, BunnySystem, DrawSystem2D>, 1000, 1000);
  //   World k = std::move(testWorld);

  //   std::vector<World> worlds;
  //   worlds.reserve(2);
  //   worlds.push_back(std::move(k));
  //   Log::Trace("Debug: test World constructed successfully");
  // }

  auto& engine = Engine::Get();
  Log::Trace("Engine acquired");

  auto scene = engine.AddScene<GameScene>();
  Log::Trace("Scene added");

  InitWindow(INIT_WIDTH, INIT_HEIGHT, TITLE);
  Log::Trace("Window initialized");

  try {
    scene->CreateWorld(RegisterComponents(), RegisterSystems(), 100, 100);
  } catch (const std::exception& e) {
    Log::Critical("CreateWorld exception: {}", e.what());
    return 1;
  } catch (...) {
    Log::Critical("CreateWorld unknown exception");
    return 1;
  }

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
