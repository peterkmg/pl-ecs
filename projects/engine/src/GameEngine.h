#pragma once

#include "ecs/Component.h"
#include "ecs/Registry.h"
#include "ecs/System.h"
#include "managers/ActionManager.h"
#include "managers/ComponentStorage.h"
#include "managers/EntityManager.h"
// #include "managers/SceneManager.h"
#include "managers/SystemManager.h"

constexpr u32_t kDefaultCapacity  = 100;
constexpr u32_t kDefaultIncrement = 100;

class GameEngine {
  ComponentStorage m_storage;
  EntityManager    m_entityManager;
  SystemManager    m_systemManager;
  // SceneManager     m_sceneManager;
  ActionManager m_actionManager;
  // EventManager     m_eventManager;

 public:
  GameEngine(const GameEngine&)            = delete;
  GameEngine(GameEngine&&)                 = delete;
  GameEngine& operator=(const GameEngine&) = delete;
  GameEngine& operator=(GameEngine&&)      = delete;
  ~GameEngine()                            = default;

  template <DerivedComponent... C, DerivedSystem... S>
  explicit GameEngine(EngineComponents<C...>& /*unused*/, EngineSystems<S...>& esys,
                      u32_t a_initialCapacity = kDefaultCapacity, u32_t a_resizeIncrement = kDefaultIncrement)
      : m_storage(tag_list<C...>, a_initialCapacity, a_resizeIncrement),
        m_entityManager(m_storage, a_initialCapacity, a_resizeIncrement),
        m_systemManager(tag_list<S...>, *this),
        m_actionManager(*this) {}

  void Update() {
    m_entityManager.ManageEntityFlow();
    m_systemManager.ExecuteUpdateSystems();
  }

  void Render() { m_systemManager.ExecuteRenderSystems(); }

  [[nodiscard]] auto& GetEntityManager() { return m_entityManager; }
  [[nodiscard]] auto& GetComponentStorage() { return m_storage; }
  [[nodiscard]] auto& GetSystemManager() { return m_systemManager; }
  // [[nodiscard]] auto& GetSceneManager() { return m_sceneManager; }
  [[nodiscard]] auto& GetActionManager() { return m_actionManager; }
  // [[nodiscard]] auto& GetEventManager() { return m_eventManager; }
};
