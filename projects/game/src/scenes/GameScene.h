#pragma once
#include <Scene.h>
#include <raylib.h>

#include "Components.h"
#include "util/Logger.h"

class GameScene : public Scene {
 public:
  using Scene::Scene;  // use parents constructor

  [[nodiscard]] std::span<Binding> KeyBindings() const override {
    // NOLINTNEXTLINE (cppcoreguidelines-avoid-c-arrays)
    static constexpr Binding bindings[] = {
        {KEY_W,  "PLAYER_MOVE_FORWARD"},
        {KEY_S, "PLAYER_MOVE_BACKWARD"},
        {KEY_A,     "PLAYER_MOVE_LEFT"},
        {KEY_D,    "PLAYER_MOVE_RIGHT"},
        {KEY_C,       "CLEAR_ENTITIES"}
    };

    return bindings;
  }

  [[nodiscard]] std::span<Binding> MouseBindings() const override {
    // NOLINTNEXTLINE (cppcoreguidelines-avoid-c-arrays)
    static constexpr Binding bindings[] = {
        {MOUSE_BUTTON_LEFT, "BUNNY"},
    };

    return bindings;
  }

  void Initialize() override {
    Log::Get().Info("GameScene::Initialize");

    // Create a simple test entity to verify rendering works
    auto tex = LoadTexture("resources/wabbit_alpha.png");
    m_entities.CreateEntity(CTexture2D(tex),
                            CPosition2D({
                                {.x = 100.0F, .y = 100.0F}
    }),
                            CVelocity2D({{.x = 2.0F, .y = 1.5F}}), CColor(WHITE));

    Log::Get().Info("Created test bunny entity - you should see one bouncing bunny");
    Log::Get().Info("Click left mouse to spawn 5000 more bunnies!");
    Log::Get().Info("Press 'C' to clear all entities (tests memory cleanup)");

    // CCamera3D cam({
    //     .position   = Vector3{0.0F, 10.0F, 10.0F},
    //     .target     = Vector3{0.0F,  0.0F,  0.0F},
    //     .up         = Vector3{0.0F,  1.0F,  0.0F},
    //     .fovy       = 45.0F,
    //     .projection = CAMERA_PERSPECTIVE
    // });

    // m_entities.CreateLabeledEntity("camera", cam);

    // // ground
    // m_entities.CreateEntity(CPosition3D({0.0F, 0.0F, 0.0F}), CMesh(GenMeshPlane(10.0F, 10.0F, 1, 1)),
    //                         CColor(LIGHTGRAY));
    // // cube1
    // m_entities.CreateEntity(CPosition3D({-1.0F, 0.0F, -1.0F}), CMesh(GenMeshCube(1.0F, 1.0F, 1.0F)),
    //                         CColor(RED));
    // // cube2
    // m_entities.CreateEntity(CPosition3D({0.0F, 0.0F, 0.0F}), CMesh(GenMeshCube(1.0F, 1.0F, 1.0F)),
    //                         CColor(GREEN));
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
