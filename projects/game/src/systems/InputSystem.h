#pragma once

#include <System.h>
#include <World.h>
#include <raylib.h>

#include "ActionType.h"

class InputSystem : public System {
 public:
  void RegisterInterests(World& a_world) override {
    a_world.RegisterForRunPhase(RunPhase::PRE_UPDATE, ProcessInput);
  }

  static void ProcessInput(World& world) {
    if (IsKeyPressed(KEY_C)) { world.TriggerAction(ActionType::BS_CLEAR, ActionState::BEGIN); }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      world.TriggerAction(ActionType::BS_SPAWN, ActionState::BEGIN);
    }
  }
};
