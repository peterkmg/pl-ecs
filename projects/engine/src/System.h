#pragma once

#include <concepts>

class World;

enum class RunPhase : u8_t {
  PRE_UPDATE = 0,
  UPDATE,
  POST_UPDATE,
  PRE_RENDER,
  RENDER,
  POST_RENDER,
  MAX
};

enum class ActionState : u8_t {
  BEGIN,
  END,
};

enum class ActionType : u32_t;

class System {
 public:
  System(const System&)            = default;
  System(System&&)                 = default;
  System& operator=(const System&) = default;
  System& operator=(System&&)      = default;
  virtual ~System()                = default;
  System()                         = default;

  virtual void RegisterInterests(World&) = 0;
};

template <typename S>
concept DerivedSystem = std::derived_from<S, System>;
