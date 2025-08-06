#pragma once

#include <Scene.h>
#include <ecs/System.h>
#include <fmt/core.h>
#include <raylib.h>

#include "Components.h"
#include "managers/ActionManager.h"
#include "util/Logger.h"

class BunnySystem : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForAction("BUNNY", OnLeftClick);
  }

  static void OnLeftClick(Scene& a_scene, ActionState a_state) {
    if (a_state != ActionState::BEGIN) { return; }

    static auto tex = LoadTexture("resources/wabbit_alpha.png");

    for (auto i = 0; i < 5000; ++i) {
      a_scene.Entities().CreateEntity(CTexture2D(tex), CPosition2D(GetMousePosition()),
                                      CVelocity2D({
                                          {.x = static_cast<f32_t>(GetRandomValue(-250, 250)) / 60.0F,
                                           .y = static_cast<f32_t>(GetRandomValue(-250, 250)) / 60.0F}
      }),
                                      CColor({{.r = static_cast<u8_t>(GetRandomValue(50, 240)),
                                               .g = static_cast<u8_t>(GetRandomValue(50, 240)),
                                               .b = static_cast<u8_t>(GetRandomValue(50, 240)),
                                               .a = 255}}));
    }

    Log::Get().Info(fmt::format("Created 5000 bunnies, max entity ID: {}", a_scene.Entities().GetMaxId()));
  }
};
