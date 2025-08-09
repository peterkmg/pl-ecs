#pragma once

#include <ankerl/unordered_dense.h>

#include <algorithm>
#include <cstddef>
#include <execution>
#include <functional>
#include <memory>
#include <queue>
#include <ranges>
#include <string_view>

#include "Component.h"
#include "ComponentPool.h"
#include "Registry.h"
#include "util/Logger.h"

enum class ActionState : uint8_t {
  BEGIN,
  END,
};

class World {
  friend class Scene;

  using action_map_t =
      ankerl::unordered_dense::map<std::string_view, std::vector<void (*)(World&, ActionState)>>;

  std::vector<ComponentPool>           m_pools;    // contiguous pools per component type
  std::vector<std::unique_ptr<System>> m_systems;  // contiguous systems by ownership

  std::function<size_t()> GetComponentCount;
  std::function<size_t()> GetSystemCount;

  std::function<size_t(std::type_index)> GetComponentIndex;
  std::function<size_t(std::type_index)> GetSystemIndex;

  action_map_t                               m_actionCallbacks;
  std::vector<std::vector<void (*)(World&)>> m_systemCallbacks;  // callbacks for each run phase

  std::vector<int32_t> m_activeEntities;                         // 1 for active, 0 for inactive
  size_t               m_entityCount  = 0;
  size_t               m_nextEntityId = 0;
  std::queue<size_t>   m_reusableEntityIds;

  size_t m_resizeIncrement;

  void                 ResizeVectors();
  void                 ReserveSystemVectorsInitial(size_t a_initialCapacity);
  [[nodiscard]] bool   IsInvalidEntity(size_t a_entityId) const;
  [[nodiscard]] size_t AssignEntityId();

  template <DerivedComponent C>
  void AttachComponentUnsafe(size_t a_entityId, C&& a_component) {
    m_pools[GetComponentIndex(typeid(C))].AttachComponent(a_entityId, std::forward<C>(a_component));
  }

  template <DerivedComponent C>
  void DetachComponentUnsafe(size_t a_entityId) {
    m_pools[GetComponentIndex(typeid(C))].DetachComponent(a_entityId);
  }

  template <DerivedComponent C>
  auto& GetComponentUnsafe(this auto&& self, size_t a_entityId) {
    return self.m_pools[self.GetComponentIndex(typeid(C))].template GetComponent<C>(a_entityId);
  }

  template <DerivedComponent C>
  [[nodiscard]] bool HasComponentUnsafe(size_t a_entityId) const {
    return m_pools[GetComponentIndex(typeid(C))].HasComponent(a_entityId);
  }

  template <DerivedComponent... Cs>
  void ConfigureComponents(RegisteredComponents<Cs...> a_rc, size_t a_compCapacityInit,
                           size_t a_compCapacityInc) {
    GetComponentIndex = a_rc.GetComponentIndex;
    GetComponentCount = a_rc.GetComponentCount;
    (m_pools.emplace_back(tag<Cs>, a_compCapacityInit, a_compCapacityInc), ...);
  }

  template <DerivedSystem... Ss>
  void ConfigureSystems(RegisteredSystems<Ss...> a_rs) {
    GetSystemIndex = a_rs.GetSystemIndex;
    GetSystemCount = a_rs.GetSystemCount;

    m_systemCallbacks.resize(static_cast<size_t>(RunPhase::MAX));
    m_systems.reserve(sizeof...(Ss));
    (m_systems.emplace_back(new Ss()), ...);
    for (auto& system : m_systems) { system->RegisterInterests(*this); }
  }

 public:
  World(const World&)            = default;
  World(World&&) noexcept        = default;
  World& operator=(const World&) = default;
  World& operator=(World&&)      = default;
  ~World()                       = default;

  World(size_t a_initialCapacity, size_t a_resizeIncrement)
      : m_activeEntities(a_initialCapacity, 0), m_resizeIncrement(a_resizeIncrement) {}

  [[maybe_unused]] size_t CreateEntity();
  void                    DetachAllComponents(size_t a_entityId);
  void                    DestroyEntity(size_t a_entityId);
  [[nodiscard]] size_t    GetMaxId() const;

  [[nodiscard]] auto GetActiveEntities() {
    return std::views::iota(0ULL, m_nextEntityId) |
           std::views::filter([this](size_t idx) { return m_activeEntities[idx] == 1; });
  }

  void RegisterAction(std::string_view action, std::function<void(World&, ActionState)> callback);
  void TriggerAction(std::string_view action, ActionState state);

  template <DerivedComponent... Cs>
  void AttachComponents(size_t a_entityId, Cs&&... a_components) {
    if (IsInvalidEntity(a_entityId)) { return; }
    (AttachComponentUnsafe(a_entityId, std::forward<Cs>(a_components)), ...);
  }

  template <DerivedComponent... Cs>
  [[maybe_unused]] size_t CreateEntity(Cs&&... a_components) {
    size_t entityId = CreateEntity();
    AttachComponents(entityId, std::forward<Cs>(a_components)...);
    return entityId;
  }

  template <DerivedComponent... Cs>
  void DetachComponents(size_t a_entityId) {
    if (IsInvalidEntity(a_entityId)) { return; }
    (DetachComponentUnsafe<Cs>(a_entityId), ...);
  }

  template <DerivedComponent... Cs>
  void DetachComponents(size_t a_entityId, Cs... /*unused*/) {
    DetachComponents<Cs...>(a_entityId);
  }

  template <DerivedComponent C>
  [[nodiscard]] bool HasComponent(size_t a_entityId) const {
    if (IsInvalidEntity(a_entityId)) { return false; }
    return HasComponentUnsafe<C>(a_entityId);
  }

  template <DerivedComponent... Cs>
  [[nodiscard]] bool HasComponents(size_t a_entityId) const {
    if (IsInvalidEntity(a_entityId)) { return false; }
    return (HasComponent<Cs>(a_entityId) && ...);
  }

  template <DerivedComponent C>
  [[nodiscard]] auto& GetComponent(this auto&& self, size_t a_entityId) {
    if (self.IsInvalidEntity(a_entityId) || !self.template HasComponentUnsafe<C>(a_entityId)) {
      Log::Error("Attempted to get component from invalid entity, returning dummy.");
      return MakeDummyComponent<C>();
    }

    return self.template GetComponentUnsafe<C>(a_entityId);
  }

  template <DerivedComponent... Cs>
  [[nodiscard]] auto GetActiveEntitiesWithComponents() {
    return std::views::iota(0ULL, m_nextEntityId) | std::views::filter([this](size_t entityId) {
             return m_activeEntities[entityId] == 1 && HasComponents<Cs...>(entityId);
           });
  }

  template <DerivedComponent... Cs>
  void CollectActiveEntitiesWithComponents(std::vector<size_t>& a_out) {
    a_out.clear();
    a_out.reserve(m_nextEntityId - (m_nextEntityId / 4));
    for (size_t id = 0; id < m_nextEntityId; ++id) {
      if (m_activeEntities[id] == 1 && HasComponents<Cs...>(id)) { a_out.push_back(id); }
    }
  }

  template <DerivedComponent... Cs, typename Func>
  void ForEach(Func&& a_func) {
    for (size_t entityId : GetActiveEntitiesWithComponents<Cs...>()) {
      std::forward<Func>(a_func)(entityId, GetComponent<Cs>(entityId)...);
    }
  }

  template <DerivedComponent... Cs, typename Func>
  void ForEachParallel(Func&& a_func) {
    std::vector<size_t> entities;
    CollectActiveEntitiesWithComponents<Cs...>(entities);
    std::for_each(std::execution::par, entities.begin(), entities.end(), [&](size_t entityId) {
      std::forward<Func>(a_func)(entityId, GetComponent<Cs>(entityId)...);
    });
  }

  void RegisterForRunPhase(RunPhase a_phase, void (*a_callback)(World&));

  void RegisterForAction(std::string_view a_action, void (*a_callback)(World&, ActionState));
};
