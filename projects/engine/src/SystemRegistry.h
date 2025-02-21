#pragma once

#include <tuple>

#include "ComponentRegistry.h"
#include "ComponentStorage.h"
#include "ecs/Component.h"
#include "ecs/System.h"

template <typename... T>
class EngineSystems {
 public:
  using EngineSystemsTuple = std::tuple<T...>;
};

class SystemRegistry {
 public:
  template <TupleWithDerivedComponents RCTuple, CStorage CS, typename... S>
  class Registrar {
   public:
    template <template <typename> class System>
      requires DerivedSystem<CS, System<CS>> &&
               RTupleIsSubsetOfLTuple<RCTuple, typename System<CS>::RequiredComponentsTuple>
    auto registerSystem() {
      return Registrar<RCTuple, CS, S..., System<CS>>{};
    }

    auto finishRegistration() { return EngineSystems<S...>{}; }
  };

  template <DerivedComponent... DC>
  static auto BeginRegistration(EngineComponents<DC...> /*unused*/) {
    return Registrar<
        typename EngineComponents<DC...>::EngineComponentsTuple,
        typename EngineComponents<DC...>::EngineComponentsStorage>{};
  }
};

template <typename T>
concept RegisteredSystems = requires { typename T::EngineSystemsTuple; } && requires {
  []<typename... S>(std::tuple<S...>) {
    return std::same_as<T, EngineSystems<S...>>;
  }(std::declval<typename T::EngineSystemsTuple>());
};
