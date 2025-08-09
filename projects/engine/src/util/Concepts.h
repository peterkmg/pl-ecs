#pragma once

#include <tuple>
#include <typeindex>

template <typename T, template <typename...> class Template>
concept IsInstantiationOf = requires {
  []<typename... Args>(const Template<Args...>&) { return true; }(std::declval<T>());
};

// ----- Tuples -----

template <typename T>
concept NonEmptyTuple = requires { typename std::tuple_element_t<0, T>; };

template <typename Tuple, typename T>
concept TypeInTuple = []<std::size_t... I>(std::index_sequence<I...>) {
  return (std::is_same_v<std::tuple_element_t<I, Tuple>, T> || ...);
}(std::make_index_sequence<std::tuple_size_v<Tuple>>());

template <typename Tuple, typename... T>
concept TypesInTuple = (TypeInTuple<Tuple, T> && ...);

template <typename L, typename R>
concept RTupleIsSubsetOfLTuple = []<std::size_t... I>(std::index_sequence<I...>) {
  return (TypeInTuple<L, std::tuple_element_t<I, R>> && ...);
}(std::make_index_sequence<std::tuple_size_v<R>>());

// template <typename... C, typename... S>
// concept RTypeListIsSubsetOfLTypeList = RTupleIsSubsetOfLTuple<std::tuple<C...>,
// std::tuple<S...>>;

// might be useful - https://nolte.dev/jekyll/update/2019/06/06/fun-with-tuples.html

// template <typename... C>
// using tuple_cat_t = decltype(std::tuple_cat(std::declval<C>()...));

// template <typename T, typename C>
// using append = tuple_cat_t<T, std::tuple<C>>;

template <typename>
struct tag_t {};

template <typename...>
struct tag_list_t {};

template <typename T>
inline constexpr auto tag = tag_t<T>{};

template <typename... T>
inline constexpr auto tag_list = tag_list_t<T...>{};

struct typeid_hash {
  size_t operator()(std::type_index const& a_ti) const noexcept { return a_ti.hash_code(); }
};
