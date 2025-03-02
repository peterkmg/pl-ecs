#pragma once

#include <fmt/core.h>
#include <util/Logger.h>

#include "Scene.h"
#include "ecs/System.h"
#include "managers/SystemManager.h"

class InputSystem : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(Scene& a_scene) {
    auto& actions = a_scene.Actions();

    // Iterate over key mappings
    for (const auto& [key, action] : a_scene.KeyBindings()) {
      if (IsKeyPressed(key)) {
        actions.TriggerAction(action, ActionState::BEGIN);
        Log::Get().Trace(fmt::format("Key {} pressed.", key));
      } else if (IsKeyReleased(key)) {
        actions.TriggerAction(action, ActionState::END);
        Log::Get().Trace(fmt::format("Key {} released.", key));
      }
    }

    // Iterate over mouse mappings
    for (const auto& [mouse, action] : a_scene.MouseBindings()) {
      if (IsMouseButtonPressed(mouse)) {
        actions.TriggerAction(action, ActionState::BEGIN);
        Log::Get().Trace(fmt::format("Mouse {} pressed.", mouse));
      } else if (IsMouseButtonReleased(mouse)) {
        actions.TriggerAction(action, ActionState::END);
        Log::Get().Trace(fmt::format("Mouse {} released.", mouse));
      }
    }
  }
};
