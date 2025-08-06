#pragma once

#include <array>
#include <cstddef>
#include <type_traits>

#include "Component.h"
#include "managers/ComponentManager.h"

template <DerivedComponent... Components>
class ComponentArrays {
  static constexpr size_t NUM_COMPONENTS = sizeof...(Components);

  std::array<ComponentPool*, NUM_COMPONENTS> m_pools;

  template <DerivedComponent C>
  static constexpr size_t GetComponentIndex() {
    size_t index = 0;
    (void)((std::is_same_v<C, Components> ? true : (++index, false)) || ...);
    return index;
  }

 public:
  explicit ComponentArrays(ComponentManager& componentManager) {
    size_t index = 0;
    ((m_pools[index++] = &componentManager.GetPool<Components>()), ...);
  }

  template <DerivedComponent C>
  [[nodiscard]] C& GetComponent(size_t entityId) {
    constexpr size_t index = GetComponentIndex<C>();
    return m_pools[index]->template GetComponent<C>(entityId);
  }

  template <DerivedComponent C>
  [[nodiscard]] bool HasComponent(size_t entityId) const {
    constexpr size_t index = GetComponentIndex<C>();
    return m_pools[index]->HasComponent(entityId);
  }

  [[nodiscard]] bool HasAllComponents(size_t entityId) const {
    return (HasComponent<Components>(entityId) && ...);
  }
};
