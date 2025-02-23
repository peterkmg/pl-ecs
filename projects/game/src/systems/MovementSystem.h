#pragma once
#include <ecs/System.h>
#include <fmt/core.h>
#include <util/Logger.h>

template <CStorage S>
class MovementSystem2D : public System<S, Position2D, Velocity2D> {
  void ProcessComponents(Position2D& a_position, Velocity2D& a_velocity) override {
    a_position.x += a_velocity.x;
    a_position.y += a_velocity.y;
  }

 public:
  using System<S, Position3D, Velocity3D>::System;  // Inherit constructor automatically
};

template <CStorage S>
class MovementSystem3D : public System<S, Position3D, Velocity3D> {
  void ProcessComponents(Position3D& a_position, Velocity3D& a_velocity) override {
    a_position.x += a_velocity.x;
    a_position.y += a_velocity.y;
    a_position.z += a_velocity.z;

    Log::Get()->Trace(fmt::format("Position: ({}, {}, {})", a_position.x, a_position.y, a_position.z));
  }

 public:
  using System<S, Position3D, Velocity3D>::System;  // Inherit constructor automatically
};
