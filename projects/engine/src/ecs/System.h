#pragma once

#include <concepts>
#include <memory>

#include "Component.h"
#include "ComponentStorage.h"
#include "EntityManager.h"
#include "util/GeneralConcepts.h"
#include "util/Logger.h"

class GameEngine;

class ISystem {
 public:
  ISystem()                          = default;
  ISystem(const ISystem&)            = delete;
  ISystem(ISystem&&)                 = delete;
  ISystem& operator=(const ISystem&) = delete;
  ISystem& operator=(ISystem&&)      = delete;
  virtual ~ISystem()                 = default;

  virtual void Execute() = 0;
};

template <CStorage S, DerivedComponent... DC>
class System : public ISystem {
  std::shared_ptr<S>                m_storage;
  std::shared_ptr<EntityManager<S>> m_entityManager;

 protected:
  virtual void ProcessComponents(DC&...) = 0;

 public:
  System(std::shared_ptr<S> a_storage, std::shared_ptr<EntityManager<S>> a_entityManager)
      : m_storage(a_storage), m_entityManager(a_entityManager) {}

  void Execute() override {
    if (sizeof...(DC) == 0) {
      // call with dummy parameters
      ProcessComponents(*static_cast<DC*>(nullptr)...);
      Log::Get()->Trace("System executed with no components.");
      return;
    }

    auto entities = m_entityManager->GetActiveEntities();
    for (auto entity : entities) {
      if (m_storage->template HasComponents<DC...>(entity)) {
        ProcessComponents(m_storage->template GetComponent<DC>(entity)...);
      }
    }
  }

  using RequiredComponentsTuple = std::tuple<DC...>;
};

template <typename S, typename T>
concept DerivedSystem = CStorage<S> && requires { typename T::RequiredComponentsTuple; } && requires {
  []<typename... C>(std::tuple<C...>) {
    return (std::derived_from<T, System<S, C...>> && TypesInTuple<typename S::StoredComponentsTuple, C...>);
  }(std::declval<typename T::RequiredComponentsTuple>());
};
