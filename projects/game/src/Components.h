#pragma once

#include <ecs/Component.h>

struct Position2D : Component {
  f32_t x = 0.0F;
  f32_t y = 0.0F;
};

struct Position3D : Component {
  f32_t x = 0.0F;
  f32_t y = 0.0F;
  f32_t z = 0.0F;
};

struct Velocity2D : Component {
  f32_t x = 0.0F;
  f32_t y = 0.0F;
};

struct Velocity3D : Component {
  f32_t x = 0.0F;
  f32_t y = 0.0F;
  f32_t z = 0.0F;
};

class MeshComponent : Component {
 public:
  Mesh  mesh  = {0};
  Color color = RED;
};
