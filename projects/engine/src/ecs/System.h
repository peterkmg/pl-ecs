#pragma once

#include <concepts>
#include <vector>

#include "Component.h"
#include "ComponentStorage.h"
#include "EntityManager.h"

template <CStorage S, DerivedComponent... DC>
class System {
  inline virtual void Execute(DC&...) = 0;

  S& m_storage;

 public:
  explicit System(S& a_storage) : m_storage(a_storage) {};
  System(const System&)            = delete;
  System(System&&)                 = delete;
  System& operator=(const System&) = delete;
  System& operator=(System&&)      = delete;
  virtual ~System()                = default;

  void PrepareAndExecute() { ExecuteForEach(m_storage.template GetComponentContainer<DC>()...); }

  void ExecuteForEach(std::vector<DC>&... containers) {
    auto entities = EntityManager::Get()->GetEntities();
    for (auto& entity : entities) { Execute(containers[entity.ID()]...); }
  }

  using RequiredComponentsTuple = std::tuple<DC...>;
};

template <typename S, typename T>
concept DerivedSystem = requires { typename T::RequiredComponentsTuple; } && requires {
  []<typename... C>(std::tuple<C...>) {
    return std::derived_from<T, System<S, C...>>;
  }(std::declval<typename T::RequiredComponentsTuple>());
};
