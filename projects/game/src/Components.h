#pragma once
#include <ecs/Component.h>
#include <raylib.h>

struct CPosition2D : Vector2, Component {};
struct CPosition3D : Vector3, Component {};
struct CVelocity2D : Vector2, Component {};
struct CVelocity3D : Vector3, Component {};
struct CColor : Color, Component {};
struct CMesh : Mesh, Component {};
struct CCamera3D : Camera3D, Component {};
struct CTexture2D : Texture2D, Component {};
