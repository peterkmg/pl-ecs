#pragma once

#include <Scene.h>
#include <ecs/System.h>
#include <managers/SystemManager.h>
#include <raylib.h>
#include <util/Logger.h>

#include <execution>

#include "Components.h"

class DrawSystem2D : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForRender(OnRender);
  }

  static void OnRender(Scene& a_scene) {
    for (auto entity : a_scene.Entities().GetActiveEntities()) {
      if (!a_scene.Components().HasComponents<CPosition2D, CTexture2D, CColor>(entity)) { continue; }

      auto& pos = a_scene.Components().GetComponent<CPosition2D>(entity);
      auto& tex = a_scene.Components().GetComponent<CTexture2D>(entity);
      auto& col = a_scene.Components().GetComponent<CColor>(entity);

      DrawTexture(tex, pos.x, pos.y, col);
    }

    // Log::Get().Trace("RenderSystem::OnUpdate");
  }
};

class DrawSystem3D : public System {
 public:
  void RegisterInterests(SystemManager& a_systemManager) override {
    a_systemManager.RegisterForRender(OnRender);
  }

  static void OnRender(Scene& a_scene) {
    // DrawText("Hello, World!", 100, 10, 20, DARKGRAY);
    if (!a_scene.Entities().HasActiveLabeledEntity("camera")) { return; }
    auto  cameraId = a_scene.Entities().GetEntityByLabel("camera");
    auto& camera   = a_scene.Components().GetComponent<CCamera3D>(cameraId);

    BeginMode3D(camera);

    for (auto entity : a_scene.Entities().GetActiveEntities()) {
      if (!a_scene.Components().HasComponents<CPosition3D, CMesh, CColor>(entity)) { continue; }

      auto& pos  = a_scene.Components().GetComponent<CPosition3D>(entity);
      auto& mesh = a_scene.Components().GetComponent<CMesh>(entity);
      // auto& color = a_scene.Components().GetComponent<CColor>(entity);

      DrawMesh(mesh, LoadMaterialDefault(), MatrixTranslate(pos.x, pos.y, pos.z));
    }

    EndMode3D();
    // Log::Get().Trace("RenderSystem::OnUpdate");
  }
};
