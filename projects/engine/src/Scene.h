#pragma once

#include <raylib.h>

#include <string_view>

#include "ecs/Component.h"
#include "ecs/ComponentQuery.h"
#include "ecs/Registry.h"
#include "managers/ActionManager.h"
#include "managers/ComponentManager.h"
#include "managers/EntityManager.h"
#include "managers/SystemManager.h"

constexpr u32_t kDefaultCapacity  = 50;  // Default storage capacity (number of entities)
constexpr u32_t kDefaultIncrement = 25;  // Default storage resize increment

class Scene {
  bool m_isInitialized{};

 protected:
  // NOLINTBEGIN (misc-non-private-member-variables-in-classes)
  ActionManager    m_actions;
  ComponentManager m_components;
  EntityManager    m_entities;
  SystemManager    m_systems;
  // NOLINTEND (misc-non-private-member-variables-in-classes)

  using Binding = const std::pair<const i32_t, const std::string_view>;

 public:
  Scene(const Scene&)            = delete;
  Scene(Scene&&)                 = delete;
  Scene& operator=(const Scene&) = delete;
  Scene& operator=(Scene&&)      = delete;
  virtual ~Scene()               = default;

  template <DerivedComponent... Cs, DerivedSystem... Ss>
  explicit Scene(RegisteredComponents<Cs...> /*unused*/, RegisteredSystems<Ss...> /*unused*/,
                 u32_t a_initialCapacity = kDefaultCapacity, u32_t a_resizeIncrement = kDefaultIncrement)
      : m_actions(*this),
        m_components(tag_list<Cs...>, a_initialCapacity, a_resizeIncrement),
        m_entities(m_components, a_initialCapacity, a_resizeIncrement),
        m_systems(tag_list<Ss...>, *this) {}

  [[nodiscard]] virtual std::span<Binding> KeyBindings() const { return {}; }
  [[nodiscard]] virtual std::span<Binding> MouseBindings() const { return {}; }

  template <DerivedComponent... Cs>
  [[nodiscard]] ComponentQuery<Cs...> Query() {
    return {m_entities, m_components};
  }

  virtual void Initialize() {}

  virtual void OnEnter() {};
  virtual void OnExit() {};

  virtual void PreUpdate() {}
  virtual void PostUpdate() {}

  void Update() {
    PreUpdate();
    m_entities.ManageEntityFlow();
    m_systems.ExecuteUpdateSystems();
    PostUpdate();
  }

  virtual void PreRender() {}
  virtual void PostRender() {}

  void Render() {
    PreRender();
    m_systems.ExecuteRenderSystems();
    PostRender();
  }

  // getters
  [[nodiscard]] bool  IsInitialized() const { return m_isInitialized; }
  [[nodiscard]] auto& Entities() { return m_entities; }
  [[nodiscard]] auto& Components() { return m_components; }
  [[nodiscard]] auto& Systems() { return m_systems; }
  [[nodiscard]] auto& Actions() { return m_actions; }

  void SetInitialized(bool a_initialized) { m_isInitialized = a_initialized; }
};

template <typename S>
concept DerivedScene = std::derived_from<S, Scene>;
