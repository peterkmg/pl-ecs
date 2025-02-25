#pragma once

#include <concepts>
#include <cstddef>

#include "Component.h"
#include "managers/ComponentStorage.h"
#include "managers/EntityManager.h"

template <DerivedComponent... C>
class System {
 protected:
  virtual void Execute() {};
  virtual void Execute(size_t /*unused*/, C&... /*unused*/) {};
  virtual void HandleAction(std::string_view /*unused*/, size_t /*unused*/, C&... /*unused*/) {}

 public:
  System()                         = default;
  System(const System&)            = delete;
  System(System&&)                 = delete;
  System& operator=(const System&) = delete;
  System& operator=(System&&)      = delete;
  virtual ~System()                = default;

  void PrepareAndExecute(CStorage auto& a_storage, EManager auto& a_entityManager) {
    if constexpr (sizeof...(C) == 0) {
      Execute();
    } else {
      std::ranges::for_each(a_entityManager.GetActiveEntities(), [this, &a_storage](size_t entity) {
        if (!a_storage.template HasComponents<C...>(entity)) { return; }
        Execute(entity, a_storage.template GetComponent<C>(entity)...);
      });
    }
  }

  using Base                    = System<C...>;
  using RequiredComponentsTuple = std::tuple<C...>;
};

template <typename S>
concept DerivedSystem = requires { typename S::Base; } && std::derived_from<S, typename S::Base>;
