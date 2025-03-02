#pragma once

#include <ankerl/unordered_dense.h>

#include <typeindex>
#include <vector>

#include "ecs/Component.h"
#include "ecs/ComponentPool.h"
#include "util/Logger.h"

class ComponentManager {
  // TODO(pk): Hopefully custom hash works, needs testing, otherwise fallback to map<size_t, ComponentPool>
  struct typeid_hash {
    size_t operator()(std::type_index const& a_ti) const noexcept { return a_ti.hash_code(); }
  };

  using StorageMap = ankerl::unordered_dense::map<std::type_index, ComponentPool, typeid_hash>;

  StorageMap m_storageMap;

  // used for error handling, should never be called ideally
  template <DerivedComponent C>
  C& MakeDummyComponent() {
    static C dummy;
    return dummy;
  }

 public:
  ComponentManager(const ComponentManager&)            = delete;
  ComponentManager(ComponentManager&&)                 = delete;
  ComponentManager& operator=(const ComponentManager&) = delete;
  ComponentManager& operator=(ComponentManager&&)      = delete;
  ~ComponentManager()                                  = default;

  template <DerivedComponent... C>
  ComponentManager(tag_list_t<C...> /*unused*/, size_t a_initialCapacity, size_t a_resizeIncrement) {
    (m_storageMap.try_emplace(typeid(C), ComponentPool(tag<C>, a_initialCapacity, a_resizeIncrement)), ...);
  }

  template <DerivedComponent C>
  [[nodiscard]] bool HasComponent(size_t a_entityId) const {
    if (auto iter = m_storageMap.find(typeid(C)); iter != m_storageMap.end()) {
      return iter->second.HasComponent(a_entityId);
    }

    Log::Get().Error("Attempted to check for non-existent component type.");
    return false;
  }

  template <DerivedComponent... C>
  [[nodiscard]] bool HasComponents(size_t a_entityId) const {
    return (HasComponent<C>(a_entityId) && ...);
  }

  template <DerivedComponent C>
  auto& GetComponent(this auto&& self, size_t a_entityId) {
    if (auto iter = self.m_storageMap.find(typeid(C)); iter != self.m_storageMap.end()) {
      return iter->second.template GetComponent<C>(a_entityId);
    }

    Log::Get().Error("Attempted to retrieve non-existent component type, returning dummy.");
    return self.template MakeDummyComponent<C>();

    // if (!self.m_storageMap.contains(typeid(C))) {
    //   Log::Get().Error("Attempted to retrieve non-existent component type, returning dummy.");
    //   return self.template MakeDummyComponent<C>();
    // }

    // return self.m_storageMap.at(typeid(C)).template GetComponent<C>(a_entityId);
  }

  template <DerivedComponent C>
  void AttachComponent(size_t a_entityId, const C& a_component) {
    if (auto iter = m_storageMap.find(typeid(C)); iter != m_storageMap.end()) {
      iter->second.template AttachComponent<C>(a_entityId, a_component);
      return;
    }

    Log::Get().Error("Attempted to attach non-existent component type.");
  }

  template <DerivedComponent C>
  void AttachComponent(size_t a_entityId, C&& a_component) {
    if (auto iter = m_storageMap.find(typeid(C)); iter != m_storageMap.end()) {
      iter->second.template AttachComponent<C>(a_entityId, std::forward<C>(a_component));
      return;
    }

    Log::Get().Error("Attempted to attach non-existent component type.");
  }

  template <DerivedComponent... C>
  void AttachComponents(size_t a_entityId, const C&... a_components) {
    (AttachComponent(a_entityId, a_components), ...);
  }

  template <DerivedComponent... C>
  void AttachComponents(size_t a_entityId, C&&... a_components) {
    (AttachComponent(a_entityId, std::forward<C>(a_components)), ...);
  }

  template <DerivedComponent C>
  void DetachComponent(size_t a_entityId) {
    if (auto iter = m_storageMap.find(typeid(C)); iter != m_storageMap.end()) {
      iter->second.template DetachComponent<C>(a_entityId);
      return;
    }

    Log::Get().Error("Attempted to detach non-existent component type.");
  }

  template <DerivedComponent... C>
  void DetachComponents(size_t a_entityId) {
    (DetachComponent<C>(a_entityId), ...);
  }
};
