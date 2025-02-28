#pragma once

#include <ankerl/unordered_dense.h>

#include <algorithm>
#include <functional>
#include <memory>
#include <string_view>

#include "ActionManager.h"
#include "ecs/Registry.h"
#include "ecs/System.h"
#include "util/GeneralConcepts.h"

class GameEngine;

class SystemManager {
  friend class GameEngine;

  GameEngine& m_engine;  // NOLINT (cppcoreguidelines-avoid-const-or-ref-data-members)

  std::vector<std::unique_ptr<System>>          m_systems;
  std::vector<std::function<void(GameEngine&)>> m_updateSystems;
  std::vector<std::function<void(GameEngine&)>> m_renderSystems;

  template <DerivedSystem... S>
  explicit SystemManager(tag_list_t<S...> /*unused*/, GameEngine& a_engine) : m_engine(a_engine) {
    m_systems.reserve(sizeof...(S));
    (m_systems.push_back(std::make_unique<S>()), ...);
    for (auto& system : m_systems) { system->RegisterInterests(*this); }
  }

 public:
  void ExecuteUpdateSystems();
  void ExecuteRenderSystems();

  void RegisterForUpdate(std::function<void(GameEngine&)>&& a_updateCallback);
  void RegisterForRender(std::function<void(GameEngine&)>&& a_renderCallback);
  void RegisterForAction(std::string_view                                a_action,
                         std::function<void(GameEngine&, ActionState)>&& a_callback);
  // void RegisterForEvent(std::string_view a_event, std::function<void()>&& a_callback);
};
