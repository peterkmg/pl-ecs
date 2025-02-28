#pragma once

#include <typeinfo>
#include <unordered_map>
#include <vector>

#include "ecs/Component.h"
#include "ecs/ComponentPool.h"

class ComponentStorage {
  using ComponentPools = std::vector<ComponentPool>;

  std::vector<ComponentPool>         m_pools;                 // type-erased storage for component pools
  std::unordered_map<size_t, size_t> m_componentTypeToIndex;  // typeid hash -> pool index

  template <typename C>
  [[nodiscard]] size_t GetComponentIndex() const {
    return m_componentTypeToIndex.find(typeid(C).hash_code())->second;
  }

 public:
  ComponentStorage(const ComponentStorage&)            = delete;
  ComponentStorage(ComponentStorage&&)                 = delete;
  ComponentStorage& operator=(const ComponentStorage&) = delete;
  ComponentStorage& operator=(ComponentStorage&&)      = delete;
  ~ComponentStorage()                                  = default;

  template <DerivedComponent... C>
  ComponentStorage(tag_list_t<C...> /*unused*/, size_t a_initialCapacity, size_t a_resizeIncrement) {
    m_pools.reserve(sizeof...(C));
    m_componentTypeToIndex.reserve(sizeof...(C));
    (m_pools.emplace_back(ComponentPool(tag<C>, a_initialCapacity, a_resizeIncrement)), ...);
    size_t idx = 0;
    ((m_componentTypeToIndex[typeid(C).hash_code()] = idx++), ...);
  }

  template <DerivedComponent C>
  [[nodiscard]] bool HasComponent(size_t a_entityId) const {
    return m_pools[GetComponentIndex<C>()].HasComponent(a_entityId);
  }

  template <DerivedComponent... C>
  [[nodiscard]] bool HasComponents(size_t a_entityId) const {
    return (HasComponent<C>(a_entityId) && ...);
  }

  template <DerivedComponent C>
  auto& GetComponent(this auto&& self, size_t a_entityId) {
    return self.m_pools[self.template GetComponentIndex<C>()].template GetComponent<C>(a_entityId);
  }

  template <DerivedComponent C>
  void AttachComponent(size_t a_entityId, C&& a_component) {
    m_pools[GetComponentIndex<C>()].AttachComponent(a_entityId, std::forward<C>(a_component));
  }

  template <DerivedComponent... C>
  void AttachComponents(size_t a_entityId, C&&... a_components) {
    (AttachComponent(a_entityId, std::forward<C>(a_components)), ...);
  }

  template <DerivedComponent C>
  void DetachComponent(size_t a_entityId) {
    m_pools[GetComponentIndex<C>()].template DetachComponent<C>(a_entityId);
  }

  template <DerivedComponent... C>
  void DetachComponents(size_t a_entityId) {
    (DetachComponent<C>(a_entityId), ...);
  }
};
