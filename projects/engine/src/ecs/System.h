#pragma once

#include <concepts>

class SystemManager;

class System {
 public:
  System(const System&)            = default;
  System(System&&)                 = default;
  System& operator=(const System&) = default;
  System& operator=(System&&)      = default;
  virtual ~System()                = default;
  System()                         = default;

  virtual void RegisterInterests(SystemManager& /*unused*/) = 0;
};

template <typename S>
concept DerivedSystem = std::derived_from<S, System>;
