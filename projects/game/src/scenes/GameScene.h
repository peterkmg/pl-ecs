#pragma once
#include <Scene.h>
#include <raylib.h>

#include "util/Logger.h"

class GameScene : public Scene {
 public:
  using Scene::Scene;  // use parents constructor

  [[nodiscard]] std::span<Binding> Bindings() const override {
    // NOLINTNEXTLINE (cppcoreguidelines-avoid-c-arrays)
    static constexpr Binding bindings[] = {
        {KEY_W,  "PLAYER_MOVE_FORWARD"},
        {KEY_S, "PLAYER_MOVE_BACKWARD"},
        {KEY_A,     "PLAYER_MOVE_LEFT"},
        {KEY_D,    "PLAYER_MOVE_RIGHT"}
    };

    return bindings;
  }

  void Initialize() override {
    Log::Get().Info("GameScene::Initialize");

    // auto camera = m_entities.CreateLabeledEntity("camera", Position3D{0.0F, 10.0F, 10.0F});
    // m_components.AttachComponent(camera, CameraComponent{});
    // m_entities.CreateEntity(Position3D{0.0F, -1.0F, 0.0F}, MeshComponent(GenMeshPlane(10.0f, 10.0f, 1,
    // 1)));

    // MeshComponent cubeMesh1;
    // cubeMesh1.mesh  = GenMeshCube(1.0f, 1.0f, 1.0f);
    // cubeMesh1.color = BLUE;
    // entityManager.CreateEntity(Position3D{1.0f, 0.0f, 1.0f}, cubeMesh1, SceneTag{"Game"});

    // MeshComponent cubeMesh2;
    // cubeMesh2.mesh  = GenMeshCube(1.0f, 1.0f, 1.0f);
    // cubeMesh2.color = GREEN;
    // entityManager.CreateEntity(Position3D{-1.0f, 0.0f, -1.0f}, cubeMesh2, SceneTag{"Game"});

    // MeshComponent playerMesh;
    // playerMesh.mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    // entityManager.CreateEntity(Position3D{0.0f, 0.0f, 0.0f}, Velocity3D{0.0f, 0.0f, 0.0f}, playerMesh,
    //                            SceneTag{"Game"});
  }

  void OnEnter() override { Log::Get().Info("GameScene::OnEnter"); }
  void OnExit() override { Log::Get().Info("GameScene::OnExit"); }

  void PreRender() override {
    BeginDrawing();
    ClearBackground(RAYWHITE);
  }

  void PostRender() override {
    DrawFPS(5, 5);
    EndDrawing();
  }
};
