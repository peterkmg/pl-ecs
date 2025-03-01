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
  // might be that u8_t vector is faster?
  std::vector<bool>  m_activeEntities;
  std::queue<size_t> m_createQueue;
  std::queue<size_t> m_destroyQueue;

  ankerl::unordered_dense::map<std::string_view, size_t> m_labelToIdMap;
  ankerl::unordered_dense::map<size_t, std::string_view> m_idToLabelMap;

  size_t GetFirstInactiveId() {
    auto   iter = std::ranges::find(m_activeEntities, false);
    size_t idx  = iter - m_activeEntities.begin();

    if (iter != m_activeEntities.end()) {
      m_maxId = std::max(idx, m_maxId);
      return idx;
    }

    m_maxId = m_activeEntities.size();
    m_activeEntities.resize(m_maxId + m_resizeIncrement, false);
    return m_maxId;
  }

 public:
  EntityManager(const EntityManager&)            = delete;
  EntityManager(EntityManager&&)                 = delete;
  EntityManager& operator=(const EntityManager&) = delete;
  EntityManager& operator=(EntityManager&&)      = delete;
  ~EntityManager()                               = default;
  EntityManager(ComponentManager& a_storage, size_t a_initialCapacity, size_t a_resizeIncrement)
      : m_components(a_storage),
        m_resizeIncrement(a_resizeIncrement),
        m_activeEntities(a_initialCapacity, false) {}

  [[nodiscard]] bool IsEntityActive(size_t a_entityId) const { return m_activeEntities[a_entityId]; }
  [[nodiscard]] auto GetActiveEntities() const {
    return std::views::iota(0ULL, m_activeEntities.size()) |
           std::views::filter([this](size_t idx) { return m_activeEntities[idx]; });
  }

  void ManageEntityFlow() {
    while (!m_destroyQueue.empty()) {
      size_t entityId = m_destroyQueue.front();
      m_destroyQueue.pop();
      m_activeEntities[entityId] = false;
    }

    while (!m_createQueue.empty()) {
      size_t entityId = m_createQueue.front();
      m_createQueue.pop();
      m_activeEntities[entityId] = true;
    }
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
    return iter != m_labelToIdMap.end() && m_activeEntities[iter->second];
  }

  // TODO(pk): This has to remove entity's components as well
  void DestroyEntity(size_t a_entityId) {
    if (m_idToLabelMap.contains(a_entityId)) {
      m_labelToIdMap.erase(m_idToLabelMap[a_entityId]);
      m_idToLabelMap.erase(a_entityId);
    }

    m_destroyQueue.push(a_entityId);
  }
};
