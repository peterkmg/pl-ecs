#pragma once

#include "Component.h"
#include "System.h"

template <DerivedComponent... Cs>
struct RegisteredComponents {};

class ComponentRegistry {
 public:
  template <DerivedComponent... Cs>
  struct Registrar {
    template <DerivedComponent C>
    auto RegisterComponent() {
      return Registrar<Cs..., C>{};
    }

    auto FinishRegistration() { return RegisteredComponents<Cs...>{}; };
  };

  static auto BeginRegistration() { return Registrar<>(); }
};

template <DerivedSystem... S>
struct RegisteredSystems {};

class SystemRegistry {
 public:
  template <DerivedSystem... Ss>
  struct Registrar {
    template <DerivedSystem S>
    auto RegisterSystem() {
      return Registrar<Ss..., S>{};
    }

    auto FinishRegistration() { return RegisteredSystems<Ss...>{}; }
  };

  static auto BeginRegistration() { return Registrar<>{}; }
};
