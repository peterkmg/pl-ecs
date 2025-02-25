#pragma once

#include "ecs/Registry.h"
#include "managers/SceneManager.h"
#include "util/Logger.h"

template <RegisteredComponents RC, RegisteredSystems RS>
class GameEngine {
  RC::Storage       m_storage;
  RC::EntityManager m_entityManager;
  RS::SystemManager m_systemManager;
  SceneManager      m_sceneManager;

 public:
  GameEngine(const GameEngine&)            = delete;
  GameEngine(GameEngine&&)                 = delete;
  GameEngine& operator=(const GameEngine&) = delete;
  GameEngine& operator=(GameEngine&&)      = delete;
  ~GameEngine()                            = default;

  GameEngine(RC& /*unused*/, RS& /*unused*/, size_t a_initialCapacity, size_t a_resizeIncrement)
      : m_storage(a_initialCapacity, a_resizeIncrement),
        m_entityManager(m_storage, a_initialCapacity, a_resizeIncrement),
        m_systemManager(m_storage, m_entityManager) {}

  void Run() {
    InitWindow(800, 600, "Hello, World!");
    Log::Get()->Trace("Window initialized.");
    SetTargetFPS(60);
    Log::Get()->Trace("FPS set.");

    while (!WindowShouldClose()) {
      m_entityManager.ManageEntityFlow();
      Log::Get()->Trace("Managed entity flow.");
      m_systemManager.ExecuteSystems();
      Log::Get()->Trace("Executed systems.");
    }

    CloseWindow();
  }

  [[nodiscard]] auto& GetEntityManager() { return m_entityManager; }
  [[nodiscard]] auto& GetComponentStorage() { return m_storage; }
  [[nodiscard]] auto& GetSystemManager() { return m_systemManager; }
  [[nodiscard]] auto& GetSceneManager() { return m_sceneManager; }
};
