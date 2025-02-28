#pragma once
#include <tuple>

#include "Component.h"
#include "System.h"
#include "util/GeneralConcepts.h"

template <DerivedComponent... C>
struct EngineComponents {
  using ComponentsTuple = std::tuple<C...>;
};

class ComponentRegistry {
 public:
  template <DerivedComponent... C>
  struct Registrar {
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
};

template <DerivedSystem... S>
struct EngineSystems {};

class SystemRegistry {
 public:
  template <DerivedSystem... Ss>
  struct Registrar {
    template <DerivedSystem S>
    auto RegisterSystem() {
      return Registrar<Ss..., S>{};
    }

    auto FinishRegistration() { return EngineSystems<Ss...>{}; }
  };

  static auto BeginRegistration() { return Registrar<>{}; }
};

template <typename T>
concept RegisteredSystems = IsInstantiationOf<T, EngineSystems>;
