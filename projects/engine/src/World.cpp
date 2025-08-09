#include "World.h"

void World::ResizeVectors() {
  m_activeEntities.resize(m_activeEntities.size() + m_resizeIncrement, 0);
}

bool World::IsInvalidEntity(size_t a_entityId) const {
  return a_entityId >= m_activeEntities.size() || m_activeEntities[a_entityId] == 0;
}

size_t World::AssignEntityId() {
  if (m_reusableEntityIds.empty()) { return m_nextEntityId++; }
  auto used = m_reusableEntityIds.front();
  m_reusableEntityIds.pop();
  return used;
}

size_t World::CreateEntity() {
  size_t entityId = AssignEntityId();
  if (entityId >= m_activeEntities.size()) { ResizeVectors(); }
  m_activeEntities[entityId] = 1;
  m_entityCount++;
  return entityId;
}

void World::DetachAllComponents(size_t a_entityId) {
  if (IsInvalidEntity(a_entityId)) { return; }
  for (auto& pool : m_pools) { pool.DetachComponent(a_entityId); }
}

void World::DestroyEntity(size_t a_entityId) {
  if (IsInvalidEntity(a_entityId)) { return; }
  m_activeEntities[a_entityId] = 0;
  DetachAllComponents(a_entityId);
  m_reusableEntityIds.push(a_entityId);
  m_entityCount--;
}

void World::TriggerAction(std::string_view action, ActionState state) {
  if (auto iter = m_actionCallbacks.find(action); iter != m_actionCallbacks.end()) {
    for (auto& callback : iter->second) { callback(*this, state); }
  }
}

size_t World::GetMaxId() const { return m_nextEntityId - 1; }
void   World::RegisterForRunPhase(RunPhase a_phase, void (*a_callback)(World&)) {
  if (a_phase >= RunPhase::MAX) {
    Log::Error("Invalid run phase for registration.");
    return;
  }

  m_systemCallbacks[static_cast<size_t>(a_phase)].push_back(a_callback);
}
void World::RegisterForAction(std::string_view a_action, void (*a_callback)(World&, ActionState)) {
  if (a_action.empty()) {
    Log::Error("Attempted to register with empty action name.");
    return;
  }

  if (auto iter = m_actionCallbacks.find(a_action); iter != m_actionCallbacks.end()) {
    auto& vec = iter->second;
    if (std::ranges::find(vec, a_callback) != vec.end()) {
      Log::Warn("Callback already registered for action '{}'.", a_action);
      return;
    }

    Log::Debug("Registering callback for action '{}'.", a_action);
    vec.push_back(a_callback);
    return;
  }

  Log::Debug("Registering callback for action '{}'.", a_action);
  m_actionCallbacks[a_action] = {a_callback};
}
