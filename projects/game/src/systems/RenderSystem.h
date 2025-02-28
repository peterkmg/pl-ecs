#pragma once

#include <GameEngine.h>
#include <ecs/System.h>
#include <managers/SystemManager.h>
#include <util/Logger.h>

class RenderSystem : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(GameEngine& /*unused*/) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText("Hello, World!", 10, 10, 20, DARKGRAY);
    EndDrawing();
    // Log::Get().Trace("RenderSystem::OnUpdate");
  }
};
