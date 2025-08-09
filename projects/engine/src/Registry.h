#pragma once

#include <functional>
#include <typeindex>

#include "Component.h"
#include "System.h"

template <DerivedComponent... Cs>
struct RegisteredComponents {
  using ComponentsTuple = std::tuple<Cs...>;

  std::function<size_t(std::type_index)> GetComponentIndex = [](std::type_index type) constexpr {
    size_t idx = 0;
    (void)((type == typeid(Cs) ? true : (++idx, false)) || ...);
    return idx;
  };

  std::function<size_t()> GetComponentCount = []() constexpr { return sizeof...(Cs); };
};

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

// struct SystemFactory {
//   std::unique_ptr<System> (*create)();
// };

template <DerivedSystem... S>
struct RegisteredSystems {
  using SystemsTuple = std::tuple<S...>;

  std::function<size_t(std::type_index)> GetSystemIndex = [](std::type_index type) constexpr {
    size_t idx = 0;
    (void)((type == typeid(S) ? true : (++idx, false)) || ...);
    return idx;
  };

  std::function<size_t()> GetSystemCount = []() constexpr { return sizeof...(S); };
  // [[nodiscard]] std::vector<SystemFactory> BuildFactories() const {
  //   std::vector<SystemFactory> out;
  //   out.reserve(sizeof...(S));
  //   (out.emplace_back(SystemFactory{[]() { return std::unique_ptr<System>(new S()); }}), ...);
  //   return out;
  // }
};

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
