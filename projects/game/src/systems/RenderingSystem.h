#pragma once

#include <ecs/System.h>

template <CStorage S>
class RenderingSystem : public System<S> {
  void ProcessComponents() override {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText("Hello, World!", 10, 10, 20, DARKGRAY);
    EndDrawing();
  }

 public:
  using System<S>::System;  // Inherit constructor automatically
};
