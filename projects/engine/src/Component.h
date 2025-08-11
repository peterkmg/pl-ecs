#pragma once

#include <concepts>

struct Component {};

template <typename C>
concept DerivedComponent = std::derived_from<C, Component>;

// used for error handling, should never be called ideally
template <DerivedComponent C>
C& MakeDummyComponent() {
  static C dummy;
  return dummy;
}
