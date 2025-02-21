#pragma once

#include <tuple>
#include <vector>

#include "ecs/Component.h"

template <DerivedComponent... DC>
class ComponentStorage {
  std::tuple<std::vector<DC>...> m_storages;

 public:
  template <DerivedComponent C>
  std::vector<C>& GetComponentStorage() {
    return std::get<std::vector<C>>(m_storages);
  }
  // template <typename T>
  // void AddComponentStorage() {
  //   m_storages = std::tuple_cat(m_storages, std::tuple<std::vector<T>>());
  // }

  // template <typename T>
  // void AddComponentStorage() {
  //   m_componentStorage[std::type_index(typeid(T))] = std::vector<std::any>();
  // }

  using StoredComponentsTuple = std::tuple<DC...>;
};

template <typename T>
concept CStorage = requires { typename T::StoredComponentsTuple; } && requires {
  []<typename... C>(std::tuple<C...>) {
    return (DerivedComponent<C> && ...);
  }(std::declval<typename T::StoredComponentsTuple>());
};
