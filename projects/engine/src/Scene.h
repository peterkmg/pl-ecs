#pragma once

#include <ankerl/unordered_dense.h>

#include <limits>
#include <stdexcept>

#include "Registry.h"
#include "World.h"
#include "util/Logger.h"

class Engine;

class Scene {
  friend class Engine;

  ankerl::unordered_dense::map<size_t, World> m_worlds;

  size_t m_nextWorldId   = 0;
  size_t m_activeWorldId = std::numeric_limits<size_t>::max();  // Invalid ID initially

  bool m_isInitialized = false;

  [[nodiscard]] bool HasValidActiveWorld() const {
    return m_activeWorldId != std::numeric_limits<size_t>::max() &&
           m_worlds.contains(m_activeWorldId);
  }

  [[nodiscard]] bool CanExecuteFlow() const { return m_isInitialized && HasValidActiveWorld(); }

  void ExecuteFlow(this auto&& self) {
    if (!self.CanExecuteFlow()) { return; }

    auto& world     = self.m_worlds.at(self.m_activeWorldId);
    auto& callbacks = world.GetSystemCallbacks();

    self.PreUpdate();
    for (auto& func : callbacks[static_cast<size_t>(RunPhase::PRE_UPDATE)]) { func(world); }
    for (auto& func : callbacks[static_cast<size_t>(RunPhase::UPDATE)]) { func(world); }
    for (auto& func : callbacks[static_cast<size_t>(RunPhase::POST_UPDATE)]) { func(world); }
    self.PostUpdate();

    self.PreRender();
    for (auto& func : callbacks[static_cast<size_t>(RunPhase::PRE_RENDER)]) { func(world); }
    for (auto& func : callbacks[static_cast<size_t>(RunPhase::RENDER)]) { func(world); }
    for (auto& func : callbacks[static_cast<size_t>(RunPhase::POST_RENDER)]) { func(world); }
    self.PostRender();
  }

 public:
  Scene()                        = default;
  Scene(const Scene&)            = delete;
  Scene(Scene&&)                 = delete;
  Scene& operator=(const Scene&) = delete;
  Scene& operator=(Scene&&)      = delete;
  virtual ~Scene()               = default;

  template <DerivedComponent... Cs, DerivedSystem... Ss>
  [[maybe_unused]] std::pair<size_t, World&> CreateWorld(RegisteredComponents<Cs...> a_rc,
                                                         RegisteredSystems<Ss...>    a_rs,
                                                         size_t a_entityInitialCapacity    = 500,
                                                         size_t a_entityResizeIncrement    = 250,
                                                         size_t a_componentInitialCapacity = 1000,
                                                         size_t a_componentResizeIncrement = 500) {
    Log::Trace("Creating World");
    size_t worldId        = m_nextWorldId++;
    auto [iter, inserted] = m_worlds.emplace(
        worldId, World(a_rc, a_rs, a_entityInitialCapacity, a_entityResizeIncrement,
                       a_componentInitialCapacity, a_componentResizeIncrement));

    if (!inserted) {
      Log::Error("Failed to create world - ID collision");
      throw std::runtime_error("World creation failed");
    }

    Log::Trace("World instantiated");

    // If this is the first world, make it active
    if (!HasValidActiveWorld()) { m_activeWorldId = worldId; }

    return {worldId, iter->second};
  }

  [[nodiscard]] size_t GetActiveWorldId() const { return m_activeWorldId; }
  [[nodiscard]] size_t GetWorldCount() const { return m_worlds.size(); }
  [[nodiscard]] bool   HasWorld(size_t a_worldId) const { return m_worlds.contains(a_worldId); }

  void RemoveWorld(size_t a_worldId) {
    if (!m_worlds.contains(a_worldId)) { return; }

    m_worlds.erase(a_worldId);

    // If we removed the active world, invalidate or switch to another
    if (m_activeWorldId == a_worldId) {
      if (!m_worlds.empty()) {
        m_activeWorldId = m_worlds.begin()->first;             // Use first available world
      } else {
        m_activeWorldId = std::numeric_limits<size_t>::max();  // No worlds left
      }
    }
  }

  void ChangeActiveWorld(size_t a_worldId) {
    if (m_worlds.contains(a_worldId)) { m_activeWorldId = a_worldId; }
  }

  [[nodiscard]] auto& GetActiveWorld(this auto&& self) {
    if (!self.HasValidActiveWorld()) {
      Log::Error("Attempted to get active world but no valid active world exists");
      throw std::runtime_error("No valid active world");
    }
    return self.m_worlds.at(self.m_activeWorldId);
  }

  virtual void Initialize() {}
  virtual void OnConstruction() {}
  virtual void OnDestruction() {}
  virtual void OnEnter() {}
  virtual void OnExit() {}

  virtual void PreUpdate() {}
  virtual void PostUpdate() {}
  virtual void PreRender() {}
  virtual void PostRender() {}
};

template <typename S>
concept DerivedScene = std::derived_from<S, Scene>;
