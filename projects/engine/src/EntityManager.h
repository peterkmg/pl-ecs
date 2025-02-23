#pragma once

#include <memory>
#include <queue>
#include <ranges>
#include <vector>

#include "ComponentStorage.h"

class GameEngine;

class IEntityManager {
 protected:
  // NOLINTBEGIN (misc-non-private-member-variables-in-classes)
  size_t m_maxId = 0;
  size_t m_resizeIncrement;
  // https://stackoverflow.com/a/32821197/23635246
  // u8_t vector is probably faster than vector<bool>, uses 0 = inactive, 1 = active
  std::vector<u8_t>  m_activeEntities;
  std::queue<size_t> m_createQueue;
  std::queue<size_t> m_destroyQueue;
  // NOLINTEND (misc-non-private-member-variables-in-classes)

  IEntityManager(size_t a_initialCapacity, size_t a_resizeIncrement);

  size_t FindFirstInactiveId();

 public:
  IEntityManager(const IEntityManager&)            = delete;
  IEntityManager(IEntityManager&&)                 = delete;
  IEntityManager& operator=(const IEntityManager&) = delete;
  IEntityManager& operator=(IEntityManager&&)      = delete;
  virtual ~IEntityManager()                        = default;

  [[nodiscard]] bool IsEntityActive(size_t a_entityId) const;
  [[nodiscard]] auto GetActiveEntities() const {
    return std::views::iota(0ULL, m_activeEntities.size()) |
           std::views::filter([this](size_t idx) { return m_activeEntities[idx] == 1; });
  }

  size_t CreateEntity();
  void   DestroyEntity(size_t a_entityId);
  void   ManageEntityFlow();
};

template <CStorage S>
class EntityManager : public IEntityManager {
  std::shared_ptr<S> m_storage;

 public:
  EntityManager(std::shared_ptr<S> a_storage, size_t a_initialCapacity, size_t a_resizeIncrement)
      : IEntityManager(a_initialCapacity, a_resizeIncrement), m_storage(a_storage) {}
  template <DerivedComponent... C>
  size_t CreateEntity(C&&... a_components) {
    size_t entityId = FindFirstInactiveId();
    m_createQueue.push(entityId);
    (m_storage->AttachComponent(entityId, std::forward<C>(a_components)), ...);
    return entityId;
  }
};
