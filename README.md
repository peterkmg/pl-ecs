# PL-ECS Engine

Minimalistic, performant, header-only Entity Component System (ECS) engine built with C++23.

## Features

- **Cross-Platform & Rendering Agnostic**: Works on various platforms and rendering backends
- **Header-Only**: Zero compilation overhead, enhances compiler optimization potential
- **Dense**: Utilizes contiguous memory storage to improve cache locality and access patterns
- **Balance of type-safety and usability**: Avoids template bloat on user facing classes and APIs while maintaining type-checking
- **Modern & Clean**: Leverages latest language features for improved readability and maintainability

## Dependencies

PL-ECS depends on the following libraries:

- **[fmt](https://github.com/fmtlib/fmt)** - Fast formatting library for string operations
- **[spdlog](https://github.com/gabime/spdlog)** - Fast C++ logging library
- **[unordered_dense](https://github.com/martinus/unordered_dense)** - High-performance hash map by Martin Ankerl

## Engine Architecture

The engine follows a layered architecture:

- **Engine** - Platform abstraction layer that manages scenes
- **Scene** - Game logic layer that uses World for data operations
- **World** - Pure ECS data layer containing entities, components, and systems

### Core Components
- **ComponentPool**: Contiguous memory storage for components
- **Query**: High-performance component iteration with multiple execution strategies
- **Log**: Lightweight logging system for debugging and performance monitoring

## Basic Usage

#### Scene and World Setup

```cpp
#include <Engine.h>

// Define components
struct Position : public Component {
    float x, y, z;
};

struct Velocity : public Component {
    float dx, dy, dz;
};

// Create scene with registered components
auto components = ComponentRegistry::BeginRegistration()
    .RegisterComponent<Position>()
    .RegisterComponent<Velocity>()
    .FinishRegistration();

auto systems = SystemRegistry::BeginRegistration()
    .RegisterSystem<MovementSystem>()
    .FinishRegistration();

// Create world with optional capacity parameters
auto& scene = engine.CreateScene<MyScene>();
auto [worldId, world] = scene.CreateWorld(
    components, systems,
    500,  // entityInitialCapacity (default: 500)
    250,  // entityResizeIncrement (default: 250)
    1000, // componentInitialCapacity (default: 1000)
    500   // componentResizeIncrement (default: 500)
);
```

Registry usage is not mandatory, made purely for convenience. You can directly use template parameters when creating worlds.

```cpp
// Direct template registration without registry
auto [worldId, world] = scene.CreateWorld(
    RegisteredComponents<Position, Velocity>{},
    RegisteredSystems<MovementSystem>{} // can be an empty template if manual registration is preferred
);
```

**Important**: World IDs are stable throughout the world's lifetime. However, world references and pointers are **not guaranteed to be stable** as they are densely stored and can be moved during world addition/removal operations. World references need to be re-obtained after structural changes.

## Custom Scene Classes

Scenes can be customized by inheriting from the Scene class and overriding virtual methods:

```cpp
class CustomScene : public Scene {
public:
    void OnConstruction() override {
      // Called after scene is constructed
    }

    void OnDestruction() override {
      // Called before scene is destroyed
    }

    void OnEnter() override {
      // Called when scene becomes active
    }

    void OnExit() override {
      // Called when scene is deactivated
    }

    void Initialize() override {
      // Called when switching to the scene for the first time before OnEnter
    }

    void PreUpdate() override {
        // Called before world updates
    }

    void PostUpdate() override {
        // Called after world updates
    }

    void PreRender() override {
        // Called before rendering
    }

    void PostRender() override {
        // Called after rendering
    }
};
```

## Systems

Systems define the behavior and logic that operates on entities with specific components. They can be registered in two ways:

### Simplest system registration
```cpp
world.RegisterForRunPhase(RunPhase::UPDATE, [](World& world) {
    world.Query<Position, Velocity>().ForEach([](Position& pos, Velocity& vel) {
        pos.x += vel.dx;
        pos.y += vel.dy;
        pos.z += vel.dz;
    });
});
```

As a parameter you may pass a pointer to a static function or a lambda with or without capture.

### Alternatively: Inherit System Class

```cpp
class MovementSystem : public System {
public:
    void RegisterInterests(World& a_world) override {
        a_world.RegisterForRunPhase(RunPhase::UPDATE, [](World& world) {
            world.Query<Position, Velocity>().ForEach([](Position& pos, Velocity& vel) {
                pos.x += vel.dx;
                pos.y += vel.dy;
                pos.z += vel.dz;
            });
        });
    }
};
```

Systems that inherit from System class can be passed to world creation directly, and will automatically register their interests at world construction. This simplifies the registration process and keeps related logic organized.

### Run Phases

Systems can be registered to different execution phases:

```cpp
enum class RunPhase {
    PRE_UPDATE,
    UPDATE,
    POST_UPDATE,
    PRE_RENDER,
    RENDER,
    POST_RENDER
};
```

### Actions

Actions provide an event-driven system for handling specific triggers like input or game events. They support BEGIN and END states allowing more complex interactions:

Engine defines a placeholder ActionType enum, which needs to be populated before using actions:

```cpp
enum class ActionType : u32_t { PLAYER_JUMP, BS_SPAWN, BS_CLEAR };
```

```cpp
auto playerId = ...
world.RegisterForAction(ActionType::PLAYER_JUMP, [playerId](World& world, ActionState state) {
    if (state == ActionState::BEGIN) {
        auto& vel = world.GetComponent<Velocity>(playerId);
        vel.dy += 10.0f;
    }
});

// Now action can be triggered
world.TriggerAction(ActionType::PLAYER_JUMP, ActionState::BEGIN);
```

#### Input System Example

One of the most common use cases for actions is input handling.

```cpp
class InputSystem : public System {
public:
    void RegisterInterests(World& world) override {
        world.RegisterForRunPhase(RunPhase::PRE_UPDATE, ProcessInput);
    }

    static void ProcessInput(World& world) {
        if (IsKeyPressed(KEY_SPACE)) {
            world.TriggerAction(ActionType::PLAYER_JUMP, ActionState::BEGIN);
        }

        if (IsKeyPressed(KEY_C)) {
            world.TriggerAction(ActionType::BS_CLEAR, ActionState::BEGIN);
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            world.TriggerAction(ActionType::BS_SPAWN, ActionState::BEGIN);
        }
    }
};
```

Using action system for input processing allows to trigger actions not only from user input, but directly from game events or other systems if the need arises, which provides greater flexibility in handling game logic.

## Component Access and Queries

### Manual Component Access

```cpp
// Create entity and attach components separately
auto entity = world.CreateEntity();
world.AttachComponents(entity, Position{10.0f, 20.0f, 0.0f});

// Or create entity with components in one call
auto entity2 = world.CreateEntity(Position{10.0f, 20.0f, 0.0f}, Velocity{1.0f, 0.0f, 0.0f});

// Direct access
auto& pos = world.GetComponent<Position>(entity);
pos.x += 5.0f;
```

### Query-Based Processing
- **Sequential (`ForEach`)**: Excellent cache locality, fastest for simple operations. Processes entities in memory order.

- **Parallel (`ForEachParallel`)**: Better for heavy computation per entity, trades cache locality for parallelization. Might be faster when computation cost per entity is high.

- **Views (`ForEachViews`)**: Alternative sequential approach using C++20 ranges.

```cpp
// Sequential processing
world.Query<Position, Velocity>().ForEach([](Position& pos, Velocity& vel) {
    pos.x += vel.dx;
    pos.y += vel.dy;
    pos.z += vel.dz;
});

// Parallel processing
world.Query<Position, Velocity>().ForEachParallel([](Position& pos, Velocity& vel) {
    performComplexCalculation(pos, vel);
});

// Views-based processing
world.Query<Position, Velocity>().ForEachViews([](Position& pos, Velocity& vel) {
    pos.x += vel.dx;
    pos.y += vel.dy;
    pos.z += vel.dz;
});
```

## Current Performance Benchmarks

### Component Access Performance

| Entities   | Time (ms) | Ops/sec    |
| ---------- | --------- | ---------- |
| 1,000      | 0.023     | 42,808,219 |
| 10,000     | 0.243     | 41,213,320 |
| 100,000    | 4.195     | 23,835,629 |
| 1,000,000  | 24.518    | 40,786,527 |
| 10,000,000 | 247.161   | 40,459,424 |

### Query Performance Comparison

| Entities   | Method     | Time (ms) | Per Ent (ns) | vs Baseline |
| ---------- | ---------- | --------- | ------------ | ----------- |
| 1,000      | Sequential | 0.002     | 2.000        | 0.087x      |
|            | Parallel   | 0.013     | 13.000       | 0.565x      |
|            | Views      | 0.002     | 2.000        | 0.087x      |
|            | Baseline   | 0.023     | 23.000       | 1.00x       |
| 10,000,000 | Sequential | 27.130    | 2.713        | 0.111x      |
|            | Parallel   | 90.830    | 9.083        | 0.371x      |
|            | Views      | 27.078    | 2.708        | 0.111x      |
|            | Baseline   | 244.834   | 24.483       | 1.00x       |

### System Execution Performance

| Entities   | Time (ms) | Entities/ms |
| ---------- | --------- | ----------- |
| 1,000      | 0.002     | 500,000     |
| 10,000     | 0.026     | 382,409     |
| 100,000    | 0.310     | 322,997     |
| 1,000,000  | 3.661     | 273,134     |
| 10,000,000 | 35.155    | 284,457     |

### Entity Lifecycle Performance

| Entities  | Create (ms) | Destroy (ms) |
| --------- | ----------- | ------------ |
| 1,000     | 0.029       | 0.039        |
| 10,000    | 0.292       | 0.350        |
| 100,000   | 3.166       | 2.789        |
| 1,000,000 | 28.120      | 26.033       |

### Memory Access Performance

| Entities  | Sequential (ms) | Random (ms) |
| --------- | --------------- | ----------- |
| 1,000     | 0.005           | 0.005       |
| 10,000    | 0.055           | 0.062       |
| 100,000   | 0.614           | 1.268       |
| 1,000,000 | 6.262           | 121.612     |

## Future Work

- Component pools can be probably enhanced further, potentially introducing Archetypal component storage may dramatically improve cache coherence, and lookup time.
- Central memory management solution with custom containers where needed.
- Investigate query caching further with various benchmarks.
- Identify places which can benefit from multithreading.
