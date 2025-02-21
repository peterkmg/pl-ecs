#pragma once

#include <ecs/Component.h>

class Position2D : public Component {
 public:
  f32_t x = 0.0F;
  f32_t y = 0.0F;
};

class Position3D : public Component {
 public:
  f32_t x = 0.0F;
  f32_t y = 0.0F;
  f32_t z = 0.0F;
};

class Velocity2D : public Component {
 public:
  f32_t x = 0.0F;
  f32_t y = 0.0F;
};

class Velocity3D : public Component {
 public:
  f32_t x = 0.0F;
  f32_t y = 0.0F;
  f32_t z = 0.0F;
};
