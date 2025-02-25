#pragma once

#include <ecs/System.h>

class RenderSystem : public System<> {
  void Execute() override {  // NOLINT (readability-convert-member-functions-to-static)
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText("Hello, World!", 10, 10, 20, DARKGRAY);
    EndDrawing();
  }
};
