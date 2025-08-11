#pragma once
#include <System.h>
#include <World.h>
#include <fmt/core.h>
#include <raylib.h>
#include <util/Logger.h>

class MovementSystem2D : public System {
 public:
  void RegisterInterests(World& a_world) override {
    a_world.RegisterForRunPhase(RunPhase::UPDATE, MoveEntities);
  }

  static void MoveEntities(World& a_world) {
    a_world.Query<CPosition2D, CVelocity2D>().ForEach([](size_t /*entity*/, auto& pos, auto& vel) {
      pos.x += vel.x;
      pos.y += vel.y;

      if (pos.x > static_cast<f32_t>(GetScreenWidth()) || pos.x < 0) { vel.x *= -1; }
      if (pos.y > static_cast<f32_t>(GetScreenHeight()) || pos.y < 0) { vel.y *= -1; }
    });
  }
};

// class MovementSystem3D : public System {
//  public:
//   void RegisterInterests(SystemManager& a_systemManager) override {
//     a_systemManager.RegisterForUpdate(OnUpdate);
//   }

//   static void OnUpdate(Scene& a_scene) {
//     a_scene.Query<CPosition3D, CVelocity3D>().ForEachSequential(
//         [](size_t /*entity*/, auto& pos, auto& vel) {
//           pos.x += vel.x;
//           pos.y += vel.y;
//           pos.z += vel.z;
//         });
//   }
// };
