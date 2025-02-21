#pragma once
#include <concepts>
#include <tuple>
#include <type_traits>

class Component {
 public:
  Component(const Component&)            = default;
  Component(Component&&)                 = delete;
  Component& operator=(const Component&) = default;
  Component& operator=(Component&&)      = delete;
  virtual ~Component()                   = default;
};

template <typename T, template <typename...> class Template>
concept IsInstantiationOf =
    requires { []<typename... Args>(const Template<Args...>&) { return true; }(std::declval<T>()); };

template <typename C>
concept DerivedComponent = std::derived_from<C, Component>;

template <typename... C>
concept DerivedComponents = (DerivedComponent<C> && ...);

template <typename T>
concept NonEmptyTuple = requires { typename std::tuple_element_t<0, T>; };

template <typename T>
concept TupleWithDerivedComponents = requires {
  []<std::size_t... I>(std::index_sequence<I...>) {
    return (DerivedComponent<std::tuple_element_t<I, T>> && ...);
  }(std::make_index_sequence<std::tuple_size_v<T>>());
};

template <typename T, typename C>
concept TypeInTuple = []<std::size_t... I>(std::index_sequence<I...>) {
  return (std::is_same_v<std::tuple_element_t<I, T>, C> || ...);
}(std::make_index_sequence<std::tuple_size_v<T>>());

template <typename T, typename... C>
concept TypeListIsSubsetOfTuple = (TypeInTuple<T, C> && ...);

template <typename L, typename R>
concept RTupleIsSubsetOfLTuple = []<std::size_t... I>(std::index_sequence<I...>) {
  return (TypeInTuple<L, std::tuple_element_t<I, R>> && ...);
}(std::make_index_sequence<std::tuple_size_v<R>>());

template <typename T>
concept NonEmptyTupleWithDerivedComponents = NonEmptyTuple<T> && TupleWithDerivedComponents<T>;

template <typename... C>
using ComponentTuple = std::tuple<C...>;

// https://nolte.dev/jekyll/update/2019/06/06/fun-with-tuples.html

// template <typename... C>
// using tuple_cat_t = decltype(std::tuple_cat(std::declval<C>()...));

// template <typename T, typename C>
// using append = tuple_cat_t<T, std::tuple<C>>;
