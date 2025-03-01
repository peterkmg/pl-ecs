#pragma once

#include <Scene.h>
#include <ecs/System.h>
#include <managers/SystemManager.h>
#include <raylib.h>
#include <util/Logger.h>

class DrawSystem3D : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForUpdate(OnUpdate);
  }

  static void OnUpdate(Scene& a_scene) {
    DrawText("Hello, World!", 100, 10, 20, DARKGRAY);
    // std::ranges::for_each(a_scene.Entities().GetActiveEntities(), [&](size_t entity) {
    //   if (!a_scene.Components().HasComponents<Position3D, MeshComponent>(entity)) { return; }

    //   auto& pos  = a_scene.Components().GetComponent<Position3D>(entity);
    //   auto& mesh = a_scene.Components().GetComponent<MeshComponent>(entity);

    //   DrawMesh(mesh, LoadMaterialDefault(), MatrixTranslate(pos.x, pos.y, pos.z));
    // });
    // Log::Get().Trace("RenderSystem::OnUpdate");
  }
};
