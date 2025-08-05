#pragma once

#include <ankerl/unordered_dense.h>

#include <algorithm>
#include <queue>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

#include "ComponentManager.h"

class EntityManager {
  ComponentManager& m_components;

  size_t m_maxId = 0;
  size_t m_resizeIncrement;
  // https://stackoverflow.com/a/32821197/23635246
  // tested that i32_t is faster here that bool, 1 == active, 0 == inactive
  std::vector<i32_t> m_active;
  std::vector<i32_t> m_entities;
  std::queue<size_t> m_createQueue;
  std::queue<size_t> m_destroyQueue;

  ankerl::unordered_dense::map<std::string_view, size_t> m_labelToIdMap;
  ankerl::unordered_dense::map<size_t, std::string_view> m_idToLabelMap;

  size_t GetFirstInactiveId() {
    auto   iter = std::ranges::find(m_entities, false);
    size_t idx  = iter - m_entities.begin();

    if (iter != m_entities.end()) {
      m_maxId         = std::max(idx, m_maxId);
      m_entities[idx] = 1;
      return idx;
    }

    m_maxId = m_entities.size();
    m_entities.resize(m_maxId + m_resizeIncrement, 0);
    m_entities[m_maxId] = 1;
    return m_maxId;
  }

  void ActivateEntity(size_t a_entityId) {
    if (a_entityId >= m_active.size()) { m_active.resize(a_entityId + m_resizeIncrement, 0); }
    m_active[a_entityId] = 1;
  }

 public:
  EntityManager(const EntityManager&)            = delete;
  EntityManager(EntityManager&&)                 = delete;
  EntityManager& operator=(const EntityManager&) = delete;
  EntityManager& operator=(EntityManager&&)      = delete;
  ~EntityManager()                               = default;
  EntityManager(ComponentManager& a_storage, size_t a_initialCapacity, size_t a_resizeIncrement)
      : m_components(a_storage), m_resizeIncrement(a_resizeIncrement), m_active(a_initialCapacity, 0) {}

  [[nodiscard]] bool IsActive(size_t a_entityId) const { return m_active[a_entityId] == 1; }

  [[nodiscard]] auto GetActiveEntities() const {
    return std::views::iota(0ULL, m_active.size()) |
           std::views::filter([this](size_t idx) { return m_active[idx] == 1; });
  }

  template <DerivedComponent... C>
  [[nodiscard]] auto GetActiveWithComponents() const {
    return std::views::iota(0ULL, m_active.size()) | std::views::filter([this](size_t idx) {
             return m_active[idx] && m_components.HasComponents<C...>(idx);
           });
  }

  void ManageEntityFlow() {
    while (!m_destroyQueue.empty()) {
      size_t entityId = m_destroyQueue.front();
      m_destroyQueue.pop();
      m_entities[entityId] = 0;
    }

    while (!m_createQueue.empty()) {
      size_t entityId = m_createQueue.front();
      m_createQueue.pop();
      ActivateEntity(entityId);
    }
  }

  size_t CreateEntity() {
    size_t entityId = GetFirstInactiveId();
    m_createQueue.push(entityId);
    return entityId;
  }

  template <DerivedComponent... C>
  size_t CreateEntity(const C&... a_components) {
    size_t entityId = GetFirstInactiveId();
    m_createQueue.push(entityId);
    if constexpr (sizeof...(C) > 0) { m_components.AttachComponents(entityId, a_components...); }
    return entityId;
  }

  template <DerivedComponent... C>
  size_t CreateEntity(C&&... a_components) {
    size_t entityId = GetFirstInactiveId();
    m_createQueue.push(entityId);
    if constexpr (sizeof...(C) > 0) {
      m_components.AttachComponents(entityId, std::forward<C>(a_components)...);
    }
    return entityId;
  }

  template <DerivedComponent... C>
  size_t CreateLabeledEntity(std::string_view a_label, const C&... a_components) {
    size_t entityId          = CreateEntity(a_components...);
    m_labelToIdMap[a_label]  = entityId;
    m_idToLabelMap[entityId] = a_label;
    return entityId;
  }

  template <DerivedComponent... C>
  size_t CreateLabeledEntity(std::string_view a_label, C&&... a_components) {
    size_t entityId          = CreateEntity(std::forward<C>(a_components)...);
    m_labelToIdMap[a_label]  = entityId;
    m_idToLabelMap[entityId] = a_label;
    return entityId;
  }

  [[nodiscard]] size_t GetEntityByLabel(std::string_view a_label) const { return m_labelToIdMap.at(a_label); }

  [[nodiscard]] bool HasLabeledEntity(std::string_view a_label) const {
    return m_labelToIdMap.contains(a_label);
  }

  [[nodiscard]] bool HasActiveLabeledEntity(std::string_view a_label) const {
    auto iter = m_labelToIdMap.find(a_label);
    return iter != m_labelToIdMap.end() && m_active[iter->second] == 1;
  }

  void DestroyEntity(size_t a_entityId) {
    // remove all components first
    m_components.RemoveAllComponents(a_entityId);

    // clean up entity labels
    if (m_idToLabelMap.contains(a_entityId)) {
      m_labelToIdMap.erase(m_idToLabelMap[a_entityId]);
      m_idToLabelMap.erase(a_entityId);
    }

    m_active[a_entityId] = 0;
    m_destroyQueue.push(a_entityId);
  }

  [[nodiscard]] size_t GetMaxId() const { return m_maxId; }
};
