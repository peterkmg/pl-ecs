#pragma once

#include <utility>

#include "World.h"

class Engine;

class Scene {
  friend Engine;

  std::vector<World> m_worlds;

  size_t m_nextWorldId   = 0;
  size_t m_activeWorldId = 0;
  size_t m_worldCount    = 0;

  bool m_isInitialized      = false;
  bool m_isWorldInitialized = false;  // should change this logic somehow

  void ExecuteFlow(this auto&& self) {
    if (!self.m_isInitialized || !self.m_isWorldInitialized) { return; }

    auto& world = self.m_worlds[self.m_activeWorldId];

    self.PreUpdate();

    for (auto& callback : world.m_systemCallbacks[static_cast<size_t>(RunPhase::PRE_UPDATE)]) {
      callback(world);
    }

    for (auto& callback : world.m_systemCallbacks[static_cast<size_t>(RunPhase::UPDATE)]) {
      callback(world);
    }

    for (auto& callback : world.m_systemCallbacks[static_cast<size_t>(RunPhase::POST_UPDATE)]) {
      callback(world);
    }

    self.PostUpdate();

    self.PreRender();

    for (auto& callback : world.m_systemCallbacks[static_cast<size_t>(RunPhase::PRE_RENDER)]) {
      callback(world);
    }

    for (auto& callback : world.m_systemCallbacks[static_cast<size_t>(RunPhase::RENDER)]) {
      callback(world);
    }

    for (auto& callback : world.m_systemCallbacks[static_cast<size_t>(RunPhase::POST_RENDER)]) {
      callback(world);
    }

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
  [[maybe_unused]] size_t CreateWorld(RegisteredComponents<Cs...>&& a_rc,
                                      RegisteredSystems<Ss...>&&    a_rs,
                                      size_t                        a_initialCapacity = 1000,
                                      size_t                        a_resizeIncrement = 1000) {
    Log::Trace("Creating World");

    auto& world = m_worlds.emplace_back(a_initialCapacity, a_resizeIncrement);
    Log::Trace("World instantiated");

    world.ConfigureComponents(std::move(a_rc), a_initialCapacity, a_resizeIncrement);
    world.ConfigureSystems(std::move(a_rs));

    Log::Trace("World emplaced");

    m_worldCount++;
    m_isWorldInitialized = true;
    return m_nextWorldId++;
  }

  // World& GetActiveWorld() { return m_worlds[m_activeWorldId]; }

  [[nodiscard]] size_t GetActiveWorldId() const { return m_activeWorldId; }
  [[nodiscard]] size_t GetWorldCount() const { return m_worldCount; }

  void ChangeActiveWorld(size_t a_worldId) { m_activeWorldId = a_worldId; }

  World& GetActiveWorld() { return m_worlds[m_activeWorldId]; }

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
