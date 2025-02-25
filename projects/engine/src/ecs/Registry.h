#pragma once
#include <tuple>

#include "Component.h"
#include "System.h"
#include "managers/ComponentStorage.h"
#include "managers/EntityManager.h"
#include "managers/SystemManager.h"
#include "util/GeneralConcepts.h"

template <DerivedComponent... C>
class EngineComponents {
 public:
  using ComponentsTuple = std::tuple<C...>;
  using Storage         = ComponentStorage<C...>;
  using EntityManager   = EntityManager<Storage>;
};

class ComponentRegistry {
 public:
  template <DerivedComponent... C>
  class Registrar {
   public:
    template <DerivedComponent DC>
    auto RegisterComponent() {
      return Registrar<C..., DC>{};
    }

    auto FinishRegistration() { return EngineComponents<C...>{}; };
  };

  static auto BeginRegistration() { return Registrar<>(); }
};

template <typename T>
concept RegisteredComponents = requires { typename T::ComponentsTuple; } && requires {
  []<typename... C>(std::tuple<C...>) {
    return std::same_as<T, EngineComponents<C...>>;
  }(std::declval<typename T::ComponentsTuple>());
} && requires { typename T::Storage; } && requires { typename T::EntityManager; };

template <RegisteredComponents RC, DerivedSystem... S>
class EngineSystems {
 public:
  using SystemsTuple  = std::tuple<S...>;
  using SystemManager = SystemManager<typename RC::Storage, S...>;
};

class SystemRegistry {
 public:
  template <RegisteredComponents RC, DerivedSystem... S>
  class Registrar {
   public:
    template <DerivedSystem Sys>
      requires RTupleIsSubsetOfLTuple<typename RC::ComponentsTuple, typename Sys::RequiredComponentsTuple>
    auto RegisterSystem() {
      return Registrar<RC, S..., Sys>{};
    }

    auto FinishRegistration() { return EngineSystems<RC, S...>{}; }
  };

  template <RegisteredComponents RC>
  static auto BeginRegistration(RC& /*unused*/) {
    return Registrar<RC>{};
  }
};

template <typename T>
concept RegisteredSystems = requires { typename T::SystemsTuple; } &&
                            requires { typename T::SystemManager; } && IsInstantiationOf<T, EngineSystems>;
