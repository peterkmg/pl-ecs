#pragma once
#include <Scene.h>
#include <raylib.h>

#include "util/Logger.h"

class GameScene : public Scene {
 public:
  void Initialize() override {
    Log::Info("GameScene::Initialize");

    // Create a simple test entity to verify rendering works
    // auto  tex   = LoadTexture("resources/wabbit_alpha.png");
    // auto& world = GetActiveWorld();
    // world.CreateEntity(CTexture2D(tex),
    //                    CPosition2D({
    //                        {.x = 300.0F, .y = 300.0F}
    // }),
    //                    CVelocity2D({{.x = 2.0F, .y = 1.5F}}), CColor(WHITE));
    Log::Info("Spawned one bunny in Initialize");
  }

  void OnEnter() override { Log::Info("GameScene::OnEnter"); }
  void OnExit() override { Log::Info("GameScene::OnExit"); }

  void PreRender() override {
    BeginDrawing();
    ClearBackground(RAYWHITE);
  }

  void PostRender() override {
    DrawFPS(5, 5);
    EndDrawing();
  }
};
