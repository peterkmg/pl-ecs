#pragma once
#include <tuple>

#include "ComponentStorage.h"
#include "ecs/Component.h"
#include "ecs/System.h"

template <DerivedComponent... C>
class EngineComponents {
 public:
  using EngineComponentsTuple   = std::tuple<C...>;
  using EngineComponentsStorage = ComponentStorage<C...>;
};

template <typename... S>
class EngineSystems {
 public:
  using EngineSystemsTuple = std::tuple<S...>;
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

class SystemRegistry {
 public:
  template <CStorage CS, typename... S>
  class Registrar {
   public:
    template <template <typename> class Sys>
      requires DerivedSystem<CS, Sys<CS>>
    auto RegisterSystem() {
      return Registrar<CS, S..., Sys<CS>>{};
    }

    auto FinishRegistration() { return EngineSystems<S...>{}; }
  };

  template <DerivedComponent... DC>
  static auto BeginRegistration(EngineComponents<DC...>& /*unused*/) {
    return Registrar<typename EngineComponents<DC...>::EngineComponentsStorage>{};
  }
};

template <typename T>
concept RegisteredComponents = requires { typename T::EngineComponentsTuple; } && requires {
  []<typename... C>(std::tuple<C...>) {
    return std::same_as<T, EngineComponents<C...>>;
  }(std::declval<typename T::EngineComponentsTuple>());
} && requires { typename T::EngineComponentsStorage; };

template <typename T>
concept RegisteredSystems = requires { typename T::EngineSystemsTuple; } && requires {
  []<typename... S>(std::tuple<S...>) {
    return std::same_as<T, EngineSystems<S...>>;
  }(std::declval<typename T::EngineSystemsTuple>());
};
