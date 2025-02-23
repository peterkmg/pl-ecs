// #include <Logger.h>
#include <GameEngine.h>
#include <ecs/ComponentRegistry.h>
#include <ecs/SystemRegistry.h>
#include <util/Logger.h>

#include <memory>
#include <tuple>

#include "EntityManager.h"
#include "systems/MovementSystem.h"
#include "systems/RenderingSystem.h"

// TODO(pk): Move to config
constexpr i16_t INIT_WIDTH     = 1280;
constexpr i16_t INIT_HEIGHT    = 720;
constexpr i16_t INIT_FPS_LIMIT = 60;

constexpr const char* TITLE       = "Promise Land";
constexpr const char* LOG_NAME    = "pl-log";
constexpr const char* LOG_FILE    = "logs/pl.log";
constexpr const char* LOG_PATTERN = "[%H:%M:%S %z] [%^%l%$] [thread %t] %v";

// constexpr LogLevel LOG_LEVEL = LogLevel::TRACE;

i32_t main() {
  auto engineComponents = ComponentRegistry::BeginRegistration()
                              .RegisterComponent<Position3D>()
                              .RegisterComponent<Velocity3D>()
                              .FinishRegistration();

  auto engineSystems = SystemRegistry::BeginRegistration(engineComponents)
                           .registerSystem<MovementSystem3D>()
                           .registerSystem<RenderingSystem>()  // <-- Has to be last (order matters)
                           .finishRegistration();

  GameEngine engine(engineComponents, engineSystems, 1000, 200);
  auto*      log = Log::Get();

  log->Trace("Engine Initialized.");

  using CS = decltype(engineComponents)::EngineComponentsStorage;

  auto entityManager = std::static_pointer_cast<EntityManager<CS>>(engine.GetEntityManager());
  entityManager->CreateEntity(Position3D{.x = 1.0F, .y = 2.0F, .z = 3.0F},
                              Velocity3D{.x = 0.1F, .y = 0.2F, .z = 0.3F});
  engine.Run();
  return 0;
}
