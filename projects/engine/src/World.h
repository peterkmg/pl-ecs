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

#include "ComponentPool.h"
#include "Registry.h"
#include "util/Logger.h"

enum class ActionState : uint8_t {
  BEGIN,
  END,
};

class World {
  friend class Scene;

  using update_func_t = std::function<void(World&)>;
  using action_func_t = std::function<void(World&, ActionState)>;

  using update_func_list_t = std::vector<update_func_t>;
  using action_func_list_t = std::vector<action_func_t>;

  using action_map_t = ankerl::unordered_dense::map<std::string_view, action_func_t>;

  std::vector<ComponentPool>           m_pools;  // contiguous pools per component type
  std::vector<std::unique_ptr<System>> m_systems;

  // size_t (*GetComponentCount)();
  // size_t (*GetSystemCount)();

  size_t (*GetComponentIndex)(std::type_index);
  // size_t (*GetSystemIndex)(std::type_index);

  action_map_t                    m_actionCallbacks;
  std::vector<update_func_list_t> m_systemCallbacks;

  std::vector<int32_t> m_activeEntities;  // 1 for active, 0 for inactive
  size_t               m_entityCount  = 0;
  size_t               m_nextEntityId = 0;
  std::queue<size_t>   m_reusableEntityIds;

  size_t m_entityResizeIncrement;
  // size_t m_componentResizeIncrement;

  [[nodiscard]] bool IsInvalidEntity(size_t a_entityId) const {
    return a_entityId >= m_activeEntities.size() || m_activeEntities[a_entityId] == 0;
  }

  [[nodiscard]] size_t AssignEntityId() {
    if (m_reusableEntityIds.empty()) { return m_nextEntityId++; }
    auto used = m_reusableEntityIds.front();
    m_reusableEntityIds.pop();
    return used;
  }

  template <DerivedComponent C>
  void AttachComponentUnsafe(size_t a_entityId, C&& a_component) {
    size_t index = GetComponentIndex(typeid(C));
    m_pools[index].AttachComponent(a_entityId, std::forward<C>(a_component));
  }

  template <DerivedComponent C>
  void DetachComponentUnsafe(size_t a_entityId) {
    size_t index = GetComponentIndex(typeid(C));
    m_pools[index].DetachComponent(a_entityId);
  }

  template <DerivedComponent C>
  auto& GetComponentUnsafe(this auto&& self, size_t a_entityId) {
    size_t index = self.GetComponentIndex(typeid(C));
    return self.m_pools[index].template GetComponent<C>(a_entityId);
  }

  template <DerivedComponent C>
  [[nodiscard]] bool HasComponentUnsafe(size_t a_entityId) const {
    return m_pools[GetComponentIndex(typeid(C))].HasComponent(a_entityId);
  }

 public:
  World(const World&)            = default;
  World(World&&) noexcept        = default;
  World& operator=(const World&) = default;
  World& operator=(World&&)      = default;
  ~World()                       = default;

  template <DerivedComponent... Cs, DerivedSystem... Ss>
  explicit World(RegisteredComponents<Cs...> /*unused*/, RegisteredSystems<Ss...> /*unused*/,
                 size_t a_entityCapacityInitial = 5000, size_t a_entityCapacityIncrement = 5000,
                 size_t a_componentCapacityInitial   = 5000,
                 size_t a_componentCapacityIncrement = 5000)
      : GetComponentIndex(GetIndex<Cs...>),
        m_activeEntities(a_entityCapacityInitial, 0),
        m_entityResizeIncrement(a_entityCapacityIncrement) {
    (m_pools.emplace_back(tag<Cs>, a_componentCapacityInitial, a_componentCapacityIncrement), ...);

    m_systemCallbacks.resize(static_cast<size_t>(RunPhase::MAX));
    m_systems.reserve(sizeof...(Ss));
    (m_systems.emplace_back(new Ss()), ...);

    for (auto& system : m_systems) { system->RegisterInterests(*this); }
  }

  [[maybe_unused]] size_t CreateEntity() {
    size_t entityId = AssignEntityId();

    if (entityId >= m_activeEntities.size()) {
      m_activeEntities.resize(m_activeEntities.size() + m_entityResizeIncrement, 0);
    }

    m_activeEntities[entityId] = 1;
    m_entityCount++;
    return entityId;
  }

  void DetachAllComponents(size_t a_entityId) {
    if (IsInvalidEntity(a_entityId)) { return; }
    for (auto& pool : m_pools) { pool.DetachComponent(a_entityId); }
  }

  void DestroyEntity(size_t a_entityId) {
    if (IsInvalidEntity(a_entityId)) { return; }
    m_activeEntities[a_entityId] = 0;
    DetachAllComponents(a_entityId);
    m_reusableEntityIds.push(a_entityId);
    m_entityCount--;
  }

  [[nodiscard]] size_t GetMaxId() const { return m_nextEntityId - 1; }

  void RegisterForRunPhase(RunPhase a_phase, update_func_t a_func) {
    if (a_phase >= RunPhase::MAX) {
      Log::Error("Invalid run phase for registration.");
      return;
    }

    m_systemCallbacks[static_cast<size_t>(a_phase)].emplace_back(std::move(a_func));
  }

  void RegisterForAction(std::string_view a_action, action_func_t a_func) {
    if (a_action.empty()) {
      Log::Error("Attempted to register with empty action name.");
      return;
    }

    if (auto iter = m_actionCallbacks.find(a_action); iter != m_actionCallbacks.end()) {
      Log::Warn("Callback already registered for action '{}'.", a_action);
      return;
    }

    Log::Debug("Registering callback for action '{}'.", a_action);
    m_actionCallbacks[a_action] = {std::move(a_func)};
  }

  [[nodiscard]] auto& GetSystemCallbacks(this auto&& self) { return self.m_systemCallbacks; }

  [[nodiscard]] auto GetActiveEntities() {
    return std::views::iota(0ULL, m_nextEntityId) |
           std::views::filter([this](size_t idx) { return m_activeEntities[idx] == 1; });
  }

  void TriggerAction(std::string_view a_action, ActionState a_state) {
    if (auto iter = m_actionCallbacks.find(a_action); iter != m_actionCallbacks.end()) {
      iter->second(*this, a_state);
    }
  }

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
  class ComponentQuery {
    std::array<ComponentPool*, sizeof...(Cs)> m_pools;
    World*                                    m_world;

    template <DerivedComponent C>
    static constexpr size_t GetComponentIndex() {
      size_t index = 0;
      (void)((std::is_same_v<C, Cs> ? true : (++index, false)) || ...);
      return index;
    }

   public:
    explicit ComponentQuery(World* a_world) : m_world(a_world) {
      (
          [&]() {
            m_pools[GetComponentIndex<Cs>()] =
                &a_world->m_pools[a_world->GetComponentIndex(typeid(Cs))];
          }(),
          ...);
    }

    ComponentQuery(const ComponentQuery&)            = default;
    ComponentQuery& operator=(const ComponentQuery&) = default;
    ComponentQuery(ComponentQuery&&)                 = default;
    ComponentQuery& operator=(ComponentQuery&&)      = default;
    ~ComponentQuery()                                = default;

    void SetWorld(World* a_world) {
      m_world = a_world;
      (
          [&]() {
            m_pools[GetComponentIndex<Cs>()] =
                &a_world->m_pools[a_world->GetComponentIndex(typeid(Cs))];
          }(),
          ...);
    }

    // Component access methods (moved from ComponentArrays)
    template <DerivedComponent C>
    [[nodiscard]] C& GetComponent(size_t a_entityId) {
      constexpr size_t index = GetComponentIndex<C>();
      return m_pools[index]->template GetComponent<C>(a_entityId);
    }

    template <DerivedComponent C>
    [[nodiscard]] const C& GetComponent(size_t a_entityId) const {
      constexpr size_t index = GetComponentIndex<C>();
      return m_pools[index]->template GetComponent<C>(a_entityId);
    }

    template <DerivedComponent C>
    [[nodiscard]] bool HasComponent(size_t a_entityId) const {
      constexpr size_t index = GetComponentIndex<C>();
      return m_pools[index]->HasComponent(a_entityId);
    }

    [[nodiscard]] bool HasAllComponents(size_t a_entityId) const {
      return (HasComponent<Cs>(a_entityId) && ...);
    }

    template <DerivedComponent C>
    [[nodiscard]] ComponentPool& GetPool() {
      constexpr size_t index = GetComponentIndex<C>();
      return *m_pools[index];
    }

    template <DerivedComponent C>
    [[nodiscard]] const ComponentPool& GetPool() const {
      constexpr size_t index = GetComponentIndex<C>();
      return *m_pools[index];
    }

    template <typename Func>
    void ForEach(Func&& a_func) {
      const size_t maxId          = m_world->m_nextEntityId;
      const auto&  activeEntities = m_world->m_activeEntities;

      for (size_t entityId = 0; entityId < maxId; ++entityId) {
        if (activeEntities[entityId] == 1 && HasAllComponents(entityId)) {
          std::forward<Func>(a_func)(entityId, GetComponent<Cs>(entityId)...);
        }
      }
    }

    template <typename Func>
    void ForEachParallel(Func&& a_func) {
      const size_t maxId          = m_world->m_nextEntityId;
      const auto&  activeEntities = m_world->m_activeEntities;

      std::vector<size_t> validEntities;
      validEntities.reserve(maxId / 4);  // 25% match rate?

      for (size_t entityId = 0; entityId < maxId; ++entityId) {
        if (activeEntities[entityId] == 1 && HasAllComponents(entityId)) {
          validEntities.push_back(entityId);
        }
      }

      std::for_each(std::execution::par, validEntities.begin(), validEntities.end(),
                    [&](size_t entityId) {
                      std::forward<Func>(a_func)(entityId, GetComponent<Cs>(entityId)...);
                    });
    }

    template <typename Func>
    void ForEachViews(Func&& a_func) {
      const size_t maxId          = m_world->m_nextEntityId;
      const auto&  activeEntities = m_world->m_activeEntities;

      auto matchingEntities =
          std::views::iota(0ULL, maxId) | std::views::filter([&](size_t entityId) {
            return activeEntities[entityId] == 1 && HasAllComponents(entityId);
          });

      for (auto entityId : matchingEntities) {
        std::forward<Func>(a_func)(entityId, GetComponent<Cs>(entityId)...);
      }
    }

    // Count matching entities efficiently
    [[nodiscard]] size_t Count() const {
      const size_t maxId          = m_world->m_nextEntityId;
      const auto&  activeEntities = m_world->m_activeEntities;

      size_t count = 0;
      for (size_t entityId = 0; entityId < maxId; ++entityId) {
        if (activeEntities[entityId] == 1 && HasAllComponents(entityId)) { ++count; }
      }
      return count;
    }

    // Get all matching entity IDs
    [[nodiscard]] std::vector<size_t> GetMatchingEntities() const {
      const size_t maxId          = m_world->m_nextEntityId;
      const auto&  activeEntities = m_world->m_activeEntities;

      std::vector<size_t> result;
      result.reserve(maxId / 4);

      for (size_t entityId = 0; entityId < maxId; ++entityId) {
        if (activeEntities[entityId] == 1 && HasAllComponents(entityId)) {
          result.push_back(entityId);
        }
      }

      return result;
    }
  };

  template <DerivedComponent... Cs>
  [[nodiscard]] ComponentQuery<Cs...> Query() {
    // cached version performes a bit worse on large queries
    // but might be more beneficial for many small queries
    // needs more testing

    // thread_local World*                cachedWorld = this;
    // thread_local ComponentQuery<Cs...> cachedQuery(this);

    // if (cachedWorld != this) {
    //   cachedQuery.SetWorld(this);
    //   cachedWorld = this;
    // }

    // return cachedQuery;

    return ComponentQuery<Cs...>(this);
  }
};
