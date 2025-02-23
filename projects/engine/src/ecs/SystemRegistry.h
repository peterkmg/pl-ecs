#pragma once

#include <tuple>

#include "ComponentRegistry.h"
#include "ComponentStorage.h"
#include "ecs/Component.h"
#include "ecs/System.h"

template <typename... S>
class EngineSystems {
 public:
  using EngineSystemsTuple = std::tuple<S...>;
};

class SystemRegistry {
 public:
  template <CStorage CS, typename... S>
  class Registrar {
   public:
    template <template <typename> class Sys>
      requires DerivedSystem<CS, Sys<CS>>
    auto registerSystem() {
      return Registrar<CS, S..., Sys<CS>>{};
    }

    auto finishRegistration() { return EngineSystems<S...>{}; }
  };

  template <DerivedComponent... DC>
  static auto BeginRegistration(EngineComponents<DC...>& /*unused*/) {
    return Registrar<typename EngineComponents<DC...>::EngineComponentsStorage>{};
  }
};

template <typename T>
concept RegisteredSystems = requires { typename T::EngineSystemsTuple; } && requires {
  []<typename... S>(std::tuple<S...>) {
    return std::same_as<T, EngineSystems<S...>>;
  }(std::declval<typename T::EngineSystemsTuple>());
};
