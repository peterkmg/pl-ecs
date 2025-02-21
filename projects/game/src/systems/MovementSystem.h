#pragma once

#include <ecs/System.h>

template <CStorage S>
class MovementSystem2D : public System<S, Position2D, Velocity2D> {
  void Execute(Position2D& a_position, Velocity2D& a_velocity) override {
    a_position.x += a_velocity.x;
    a_position.y += a_velocity.y;
  }
};

template <CStorage S>
class MovementSystem3D : public System<S, Position3D, Velocity3D> {
  void Execute(Position3D& a_position, Velocity3D& a_velocity) override {
    a_position.x += a_velocity.x;
    a_position.y += a_velocity.y;
    a_position.z += a_velocity.z;
  }
};
