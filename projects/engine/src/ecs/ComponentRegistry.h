#pragma once

#include "ComponentStorage.h"
#include "ecs/Component.h"

template <DerivedComponent... DC>
class EngineComponents {
 public:
  using EngineComponentsTuple   = ComponentTuple<DC...>;
  using EngineComponentsStorage = ComponentStorage<DC...>;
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
concept RegisteredComponents = requires { typename T::EngineComponentsTuple; } && requires {
  []<typename... C>(std::tuple<C...>) {
    return std::same_as<T, EngineComponents<C...>>;
  }(std::declval<typename T::EngineComponentsTuple>());
} && requires { typename T::EngineComponentsStorage; };
