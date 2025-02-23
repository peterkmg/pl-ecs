#pragma once

#include <memory>
#include <vector>

#include "EntityManager.h"
#include "ecs/ComponentRegistry.h"
#include "ecs/System.h"
#include "ecs/SystemRegistry.h"

class GameEngine {
  // TODO(pk): Don't like vector of smart pointers, maybe change later (move to a templated class?)
  std::vector<std::unique_ptr<ISystem>> m_systems;
  std::shared_ptr<IComponentStorage>    m_storage;
  std::shared_ptr<IEntityManager>       m_entityManager;

 public:
  template <typename... C,
            typename... S>  // TODO(pk): Should probably do some checks with concepts here as a safeguard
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

  void Run();
  void ExecuteSystems();

  [[nodiscard]] std::shared_ptr<IEntityManager> GetEntityManager() const { return m_entityManager; }
};

// template <typename... C, typename... S>
//   GameEngine(
//       EngineComponents<C...>& /*unused*/, EngineSystems<S...>& /*unused*/, size_t a_initialCapacity,
//       size_t a_resizeIncrement
//   )
//       : m_storage(std::make_shared<ComponentStorage<C...>>(a_initialCapacity, a_resizeIncrement)),
//         m_entityManager(std::make_shared<EntityManager<ComponentStorage<C...>>>(
//             m_storage, a_initialCapacity, a_resizeIncrement
//         )) {
//     m_systems.reserve(sizeof...(S));
//     (m_systems.push_back(std::make_unique<S>(m_storage, m_entityManager)), ...);
//   }
