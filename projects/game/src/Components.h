#pragma once

#include <ecs/Component.h>
#include <raylib.h>

struct Position2D : Vector2, Component {};
struct Position3D : Vector3, Component {};
struct Velocity2D : Vector2, Component {};
struct Velocity3D : Vector3, Component {};
struct ColorComponent : Color, Component {};
struct MeshComponent : Mesh, Component {};
struct CameraComponent : Component {
  Vector3          up{0.0F, 1.0F, 0.0F};
  f32_t            fovy{60.0F};
  CameraProjection projection{CAMERA_ORTHOGRAPHIC};
  CameraMode       mode{CAMERA_THIRD_PERSON};
};
