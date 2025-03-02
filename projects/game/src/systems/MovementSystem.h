#pragma once
#include <Scene.h>
#include <ecs/System.h>
#include <fmt/core.h>
#include <managers/SystemManager.h>
#include <util/Logger.h>

#include <algorithm>
#include <execution>

#include "Components.h"
#include "managers/ActionManager.h"

class MovementSystem2D : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(Scene& a_scene) {
    auto entities = a_scene.Entities().GetActiveEntities();
    std::for_each(std::execution::par_unseq, entities.begin(), entities.end(), [&](auto entity) {
      if (!a_scene.Components().HasComponents<CPosition2D, CVelocity2D>(entity)) { return; }
      auto& pos = a_scene.Components().GetComponent<CPosition2D>(entity);
      auto& vel = a_scene.Components().GetComponent<CVelocity2D>(entity);

      pos.x += vel.x;
      pos.y += vel.y;

      if (pos.x > static_cast<f32_t>(GetScreenWidth()) || pos.x < 0) { vel.x *= -1; }
      if (pos.y > static_cast<f32_t>(GetScreenHeight()) || pos.y < 0) { vel.y *= -1; }
    });
  }
};

class MovementSystem3D : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(Scene& a_scene) {
    for (auto entity : a_scene.Entities().GetActiveEntities()) {
      if (!a_scene.Components().HasComponents<CPosition3D, CVelocity3D>(entity)) { return; }

      auto& pos = a_scene.Components().GetComponent<CPosition3D>(entity);
      auto& vel = a_scene.Components().GetComponent<CVelocity3D>(entity);

      pos.x += vel.x;
      pos.y += vel.y;
      pos.z += vel.z;

      // Log::Get().Trace(fmt::format("Position: ({}, {}, {})", pos.x, pos.y, pos.z));
    }
    // Log::Get().Trace("MovementSystem3D::OnUpdate");
  }
};
