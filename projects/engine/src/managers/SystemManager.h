#pragma once

#include <ankerl/unordered_dense.h>

#include <functional>
#include <memory>
#include <memory_resource>
#include <string_view>

#include "ActionManager.h"
#include "ecs/System.h"
#include "util/GeneralConcepts.h"

class Scene;

class SystemManager {
  friend class Scene;

  std::pmr::monotonic_buffer_resource                     m_localPool;  // deallocates last
  std::vector<std::unique_ptr<System, void (*)(System*)>> m_systems;
  std::vector<std::function<void(Scene&)>>                m_updateSystems;
  std::vector<std::function<void(Scene&)>>                m_renderSystems;

  Scene& m_scene;  // NOLINT (cppcoreguidelines-avoid-const-or-ref-data-members)

  template <DerivedSystem... Ss>
  constexpr size_t CalculatePoolSize() {
    size_t size = 0;
    ((size = (size + alignof(Ss) - 1) & ~(alignof(Ss) - 1), size += sizeof(Ss)), ...);
    return size;
  }

  template <DerivedSystem... Ss>
  explicit SystemManager(tag_list_t<Ss...> /*unused*/, Scene& a_scene)
      : m_scene(a_scene), m_localPool(CalculatePoolSize<Ss...>()) {
    m_systems.reserve(sizeof...(Ss));  // reserve space in pointer vector

    (m_systems.push_back(std::unique_ptr<System, void (*)(System*)>(
         new (m_localPool.allocate(sizeof(Ss), alignof(Ss))) Ss(), [](System* ptr) { ptr->~System(); })),
     ...);

    for (auto& system : m_systems) { system->RegisterInterests(*this); }
  }

 public:
  SystemManager(const SystemManager&)            = delete;
  SystemManager(SystemManager&&)                 = delete;
  SystemManager& operator=(const SystemManager&) = delete;
  SystemManager& operator=(SystemManager&&)      = delete;
  ~SystemManager()                               = default;

  void ExecuteUpdateSystems();
  void ExecuteRenderSystems();

  void RegisterForUpdate(std::function<void(Scene&)>&& a_updateCallback);
  void RegisterForRender(std::function<void(Scene&)>&& a_renderCallback);
  void RegisterForAction(std::string_view a_action, std::function<void(Scene&, ActionState)>&& a_callback);
  // void RegisterForEvent(std::string_view a_event, std::function<void()>&& a_callback);
};
