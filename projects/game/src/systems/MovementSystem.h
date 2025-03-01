#pragma once
#include <Scene.h>
#include <ecs/System.h>
#include <fmt/core.h>
#include <managers/SystemManager.h>
#include <util/Logger.h>

#include <algorithm>

#include "Components.h"
#include "managers/ActionManager.h"

class MovementSystem2D : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(Scene& a_scene) {}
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
  }
};
