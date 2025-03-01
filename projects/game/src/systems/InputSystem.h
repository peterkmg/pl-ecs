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
    for (const auto& [key, action] : a_scene.Bindings()) {
      if (IsKeyPressed(key)) {
        actions.TriggerAction(action, ActionState::BEGIN);
        Log::Get().Trace(fmt::format("Key {} pressed.", key));
      } else if (IsKeyReleased(key)) {
        actions.TriggerAction(action, ActionState::END);
        Log::Get().Trace(fmt::format("Key {} released.", key));
      }
    }
  }
};
