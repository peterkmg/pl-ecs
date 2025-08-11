#pragma once

#include <System.h>
#include <World.h>
#include <raylib.h>
#include <util/Logger.h>

class DrawSystem2D : public System {
 public:
  void RegisterInterests(World& a_world) override {
    a_world.RegisterForRunPhase(RunPhase::RENDER, Draw);
  }

  static void Draw(World& a_world) {
    a_world.Query<CPosition2D, CTexture2D, CColor>().ForEach(
        [](size_t /*entity*/, auto& pos, auto& tex, auto& col) {
          DrawTexture(tex, pos.x, pos.y, col);
        });
  }
};

// class DrawSystem3D : public System {
//  public:
//   static void OnRender(Scene& a_scene) {
//     // DrawText("Hello, World!", 100, 10, 20, DARKGRAY);
//     if (!a_scene.Entities().HasActiveLabeledEntity("camera")) { return; }
//     auto  cameraId = a_scene.Entities().GetEntityByLabel("camera");
//     auto& camera   = a_scene.Components().GetComponent<CCamera3D>(cameraId);

//     BeginMode3D(camera);

//     a_scene.Query<CPosition3D, CMesh, CColor>().ForEachSequential(
//         [](size_t /*entity*/, auto& pos, auto& mesh, auto& /*color*/) {
//           DrawMesh(mesh, LoadMaterialDefault(), MatrixTranslate(pos.x, pos.y, pos.z));
//         });

//     EndMode3D();
//   }
// };
