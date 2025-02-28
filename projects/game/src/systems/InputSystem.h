#pragma once

#include <fmt/core.h>
#include <util/Logger.h>

#include "GameEngine.h"
#include "ecs/System.h"
#include "managers/SystemManager.h"

class InputSystem : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(GameEngine& a_engine) {
    auto& actionManager = a_engine.GetActionManager();

    // NOLINTNEXTLINE (cppcoreguidelines-avoid-c-arrays)
    constexpr static const std::pair<const i32_t, const std::string_view> keyMappings[] = {
        {KEY_W,  "PLAYER_MOVE_FORWARD"},
        {KEY_S, "PLAYER_MOVE_BACKWARD"},
        {KEY_A,     "PLAYER_MOVE_LEFT"},
        {KEY_D,    "PLAYER_MOVE_RIGHT"}
    };

    // Iterate over key mappings
    for (const auto& [key, action] : keyMappings) {
      if (IsKeyPressed(key)) {
        actionManager.TriggerAction(action, ActionState::BEGIN);
        Log::Get().Trace(fmt::format("Key {} pressed.", key));
      } else if (IsKeyReleased(key)) {
        actionManager.TriggerAction(action, ActionState::END);
        Log::Get().Trace(fmt::format("Key {} released.", key));
      }
    }
  }
};
