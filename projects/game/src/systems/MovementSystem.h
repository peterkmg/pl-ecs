#pragma once
#include <ecs/System.h>
#include <fmt/core.h>
#include <util/Logger.h>

class MovementSystem2D : public System<Position2D, Velocity2D> {
  void Execute(size_t /*unused*/, Position2D& a_position, Velocity2D& a_velocity) override {
    a_position.x += a_velocity.x;
    a_position.y += a_velocity.y;
  }
};

class MovementSystem3D : public System<Position3D, Velocity3D> {
  void Execute(size_t /*unused*/, Position3D& a_position, Velocity3D& a_velocity) override {
    a_position.x += a_velocity.x;
    a_position.y += a_velocity.y;
    a_position.z += a_velocity.z;

    Log::Get()->Trace(fmt::format("Position: ({}, {}, {})", a_position.x, a_position.y, a_position.z));
  }
};
