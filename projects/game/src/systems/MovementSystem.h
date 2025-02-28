#pragma once
#include <GameEngine.h>
#include <ecs/System.h>
#include <fmt/core.h>
#include <managers/SystemManager.h>
#include <util/Logger.h>

#include <algorithm>

#include "Components.h"

class MovementSystem2D : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(GameEngine& a_engine) {
    std::ranges::for_each(a_engine.GetEntityManager().GetActiveEntities(), [&](size_t entity) {
      auto& pos = a_engine.GetComponentStorage().GetComponent<Position2D>(entity);
      auto& vel = a_engine.GetComponentStorage().GetComponent<Velocity2D>(entity);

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

  static void OnUpdate(GameEngine& a_engine) {
    std::ranges::for_each(a_engine.GetEntityManager().GetActiveEntities(), [&](size_t entity) {
      if (!a_engine.GetComponentStorage().HasComponents<Position3D, Velocity3D>(entity)) { return; }

      auto& pos = a_engine.GetComponentStorage().GetComponent<Position3D>(entity);
      auto& vel = a_engine.GetComponentStorage().GetComponent<Velocity3D>(entity);

      pos.x += vel.x;
      pos.y += vel.y;
      pos.z += vel.z;

      Log::Get().Trace(fmt::format("Position: ({}, {}, {})", pos.x, pos.y, pos.z));
    });
    // Log::Get().Trace("MovementSystem3D::OnUpdate");
  }
};
