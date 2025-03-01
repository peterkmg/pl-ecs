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

  static void OnUpdate(Scene& a_scene) {
    std::ranges::for_each(a_scene.Entities().GetActiveEntities(), [&](size_t entity) {
      auto& pos = a_scene.Components().GetComponent<Position2D>(entity);
      auto& vel = a_scene.Components().GetComponent<Velocity2D>(entity);

      pos.x += vel.x;
      pos.y += vel.y;

      Log::Get().Trace(fmt::format("Position: ({}, {})", pos.x, pos.y));
    });
  }
};

class MovementSystem3D : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(Scene& a_scene) {
    std::ranges::for_each(a_scene.Entities().GetActiveEntities(), [&](size_t entity) {
      if (!a_scene.Components().HasComponents<Position3D, Velocity3D>(entity)) { return; }

      auto& pos = a_scene.Components().GetComponent<Position3D>(entity);
      auto& vel = a_scene.Components().GetComponent<Velocity3D>(entity);

      pos.x += vel.x;
      pos.y += vel.y;
      pos.z += vel.z;

      // Log::Get().Trace(fmt::format("Position: ({}, {}, {})", pos.x, pos.y, pos.z));
    });
    // Log::Get().Trace("MovementSystem3D::OnUpdate");
  }
};
