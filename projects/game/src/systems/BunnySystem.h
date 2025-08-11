#pragma once

#include <System.h>
#include <World.h>
#include <fmt/core.h>
#include <raylib.h>

#include "ActionType.h"
#include "Components.h"
#include "util/Logger.h"

class BunnySystem : public System {
 public:
  void RegisterInterests(World& a_world) override {
    a_world.RegisterForAction(ActionType::BS_SPAWN, SpawnBunnies);
    a_world.RegisterForAction(ActionType::BS_CLEAR, [](World& a_world, ActionState a_state) {
      if (a_state != ActionState::BEGIN) { return; }

      size_t count = 0;

      for (auto entity : a_world.GetActiveEntities()) {
        a_world.DestroyEntity(entity);
        ++count;
      }

      Log::Info("Destroyed {} entities for memory leak test", count);
      Log::Info("Max entity ID after clear: {}", a_world.GetMaxId());
    });
  }

  static void SpawnBunnies(World& a_world, ActionState a_state) {
    Log::Trace("BunnySystem::SpawnBunnies");
    if (a_state != ActionState::BEGIN) { return; }

    static auto tex = LoadTexture("resources/wabbit_alpha.png");

    for (auto i = 0; i < 5000; ++i) {
      a_world.CreateEntity(CTexture2D(tex), CPosition2D(GetMousePosition()),
                           CVelocity2D({
                               {.x = static_cast<f32_t>(GetRandomValue(-40, 40)) / 60.0F,
                                .y = static_cast<f32_t>(GetRandomValue(-40, 40)) / 60.0F}
      }),
                           CColor({{.r = static_cast<u8_t>(GetRandomValue(50, 240)),
                                    .g = static_cast<u8_t>(GetRandomValue(50, 240)),
                                    .b = static_cast<u8_t>(GetRandomValue(50, 240)),
                                    .a = 255}}));
    }

    Log::Info("Created 5000 bunnies, max entity ID: {}", a_world.GetMaxId());
  }
};
