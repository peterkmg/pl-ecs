#pragma once

#include <algorithm>
#include <queue>
#include <ranges>
#include <utility>
#include <vector>

#include "ComponentStorage.h"

template <CStorage S>
class EntityManager {
  S& m_storage;

  size_t m_maxId = 0;
  size_t m_resizeIncrement;
  // https://stackoverflow.com/a/32821197/23635246
  // might be that u8_t vector is faster?
  std::vector<bool>  m_activeEntities;
  std::queue<size_t> m_createQueue;
  std::queue<size_t> m_destroyQueue;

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
  EntityManager(S& a_storage, size_t a_initialCapacity, size_t a_resizeIncrement)
      : m_storage(a_storage),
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

  template <typename C>
  void AttachComponent(size_t a_entityId, C&& a_component) {
    m_storage.AttachComponent(a_entityId, std::forward<C>(a_component));
  }

  template <typename... C>
  void AttachComponents(size_t a_entityId, C&&... a_components) {
    (AttachComponent(a_entityId, std::forward<C>(a_components)), ...);
  }

  template <typename C>
  void DetachComponent(size_t a_entityId) {
    m_storage.template DetachComponent<C>(a_entityId);
  }

  template <typename... C>
  void DetachComponents(size_t a_entityId) {
    (DetachComponent<C>(a_entityId), ...);
  }

  template <DerivedComponent... C>
  size_t CreateEntity(C&&... a_components) {
    size_t entityId = GetFirstInactiveId();
    m_createQueue.push(entityId);
    if constexpr (sizeof...(C) > 0) { AttachComponents(entityId, std::forward<C>(a_components)...); }
    return entityId;
  }

  // TODO(pk): This has to remove entity's components as well
  void DestroyEntity(size_t a_entityId) { m_destroyQueue.push(a_entityId); }
};

template <typename T>
concept EManager = IsInstantiationOf<T, EntityManager>;
