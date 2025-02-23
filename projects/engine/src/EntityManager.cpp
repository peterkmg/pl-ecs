#include "EntityManager.h"

IEntityManager::IEntityManager(size_t a_initialCapacity, size_t a_resizeIncrement)
    : m_resizeIncrement(a_resizeIncrement), m_activeEntities(a_initialCapacity, 0) {}

size_t IEntityManager::FindFirstInactiveId() {
  auto   iter = std::ranges::find(m_activeEntities, false);
  size_t idx  = iter - m_activeEntities.begin();

  if (iter != m_activeEntities.end()) {
    m_maxId = std::max(idx, m_maxId);
    return idx;
  }

  m_maxId = m_activeEntities.size();
  m_activeEntities.resize(m_maxId + m_resizeIncrement, 0);
  return m_maxId;
}

void IEntityManager::ManageEntityFlow() {  // Non-trivial queue processing, not inline
  while (!m_destroyQueue.empty()) {
    size_t entityId = m_destroyQueue.front();
    m_destroyQueue.pop();
    m_activeEntities[entityId] = 0;
  }

  while (!m_createQueue.empty()) {
    size_t entityId = m_createQueue.front();
    m_createQueue.pop();
    m_activeEntities[entityId] = 1;
  }
};
size_t IEntityManager::CreateEntity() {
  size_t entityId = FindFirstInactiveId();
  m_createQueue.push(entityId);
  return entityId;
}
void IEntityManager::DestroyEntity(size_t a_entityId) { m_destroyQueue.push(a_entityId); }
bool IEntityManager::IsEntityActive(size_t a_entityId) const {  // Small check, inline
  return m_activeEntities[a_entityId] == 1;
}
