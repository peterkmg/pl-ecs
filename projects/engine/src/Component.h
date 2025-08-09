#pragma once

#include "util/Concepts.h"

struct Component {};

template <typename C>
concept DerivedComponent = std::derived_from<C, Component>;

template <typename... C>
concept DerivedComponents = (DerivedComponent<C> && ...);

template <typename T>
concept TupleWithDerivedComponents = []<std::size_t... I>(std::index_sequence<I...>) {
  return (DerivedComponent<std::tuple_element_t<I, T>> && ...);
}(std::make_index_sequence<std::tuple_size_v<T>>());

template <typename T>
concept NonEmptyTupleWithDerivedComponents = NonEmptyTuple<T> && TupleWithDerivedComponents<T>;

// used for error handling, should never be called ideally
template <DerivedComponent C>
C& MakeDummyComponent() {
  static C dummy;
  return dummy;
}
