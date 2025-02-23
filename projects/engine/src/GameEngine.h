#pragma once

#include <memory>
#include <vector>

#include "ComponentStorage.h"
#include "ecs/EntityManager.h"
#include "ecs/Registry.h"

template <DerivedComponent... C>
class GameEngine {
  // TODO(pk): Don't like vector of smart pointers, maybe change later (move to a templated class?)
  std::vector<std::unique_ptr<ISystem>>                  m_systems;
  std::shared_ptr<ComponentStorage<C...>>                m_storage;
  std::shared_ptr<EntityManager<ComponentStorage<C...>>> m_entityManager;

 public:
  // TODO(pk): Should probably do some checks with concepts here as a safeguard
  template <typename... S>
  GameEngine(EngineComponents<C...>& /*unused*/, EngineSystems<S...>& /*unused*/, size_t a_initialCapacity,
             size_t a_resizeIncrement) {
    auto storage       = std::make_shared<ComponentStorage<C...>>(a_initialCapacity, a_resizeIncrement);
    auto entityManager = std::make_shared<EntityManager<ComponentStorage<C...>>>(storage, a_initialCapacity,
                                                                                 a_resizeIncrement);
    m_storage          = storage;
    m_entityManager    = entityManager;
    m_systems.reserve(sizeof...(S));
    (m_systems.push_back(std::make_unique<S>(storage, entityManager)), ...);
  }

  GameEngine(const GameEngine&)            = delete;  // delete copy constructor
  GameEngine(GameEngine&&)                 = delete;  // delete move constructor
  GameEngine& operator=(const GameEngine&) = delete;  // delete copy assignment
  GameEngine& operator=(GameEngine&&)      = delete;  // delete move assignment
  ~GameEngine()                            = default;

  void Run() {
    InitWindow(800, 600, "Hello, World!");
    Log::Get()->Trace("Window initialized.");
    SetTargetFPS(60);
    Log::Get()->Trace("FPS set.");

    while (!WindowShouldClose()) {
      Log::Get()->Trace("Entered main game loop.");
      m_entityManager->ManageEntityFlow();
      Log::Get()->Trace("Managed entity flow.");
      ExecuteSystems();
      Log::Get()->Trace("Executed systems.");
    }

    CloseWindow();
  }

  void ExecuteSystems() {
    for (auto& system : m_systems) { system->Execute(); }
  }

  // Getter for EntityManager
  [[nodiscard]] auto GetEntityManager() const { return m_entityManager; }
};
