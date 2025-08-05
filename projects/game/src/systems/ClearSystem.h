#pragma once

#include <Scene.h>
#include <ecs/System.h>
#include <fmt/core.h>
#include <util/Logger.h>
#include <vector>

#include "managers/ActionManager.h"

class ClearSystem : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForAction("CLEAR_ENTITIES", OnClear);
  }

    static void OnClear(Scene& a_scene, ActionState a_state) {
    if (a_state != ActionState::BEGIN) { return; }

    auto entities = a_scene.Entities().GetActiveEntities();
    size_t count = 0;

    // collect entity IDs first to avoid iterator invalidation
    std::vector<size_t> entityIds;
    for (auto entity : entities) {
      entityIds.push_back(entity);
    }

    for (auto entityId : entityIds) {
      a_scene.Entities().DestroyEntity(entityId);
      ++count;
    }

    Log::Get().Info(fmt::format("Destroyed {} entities for memory leak test", count));
    Log::Get().Info(fmt::format("Max entity ID after clear: {}", a_scene.Entities().GetMaxId()));
  }
};
