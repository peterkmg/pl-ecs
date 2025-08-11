#include "BenchmarkUtils.h"

#include <algorithm>
#include <random>

#include "Scene.h"

void PrintBenchmarkResult(const BenchmarkResult& a_result) {
  std::cout << std::left << std::setw(20) << a_result.testName << std::setw(10) << std::fixed
            << std::setprecision(3) << a_result.averageMs << " ms" << std::setw(10) << std::fixed
            << std::setprecision(3) << a_result.minMs << " ms" << std::setw(10) << std::fixed
            << std::setprecision(3) << a_result.maxMs << " ms" << std::setw(12)
            << a_result.entityCount << std::setw(12) << a_result.iterations << std::setw(12)
            << std::fixed << std::setprecision(0) << a_result.theoreticalFps << '\n';
}

BenchmarkResult BenchmarkComponentAccess(size_t a_entityCount, size_t a_iterations) {
  Scene scene;
  auto [worldId, world] =
      scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D, CTexture2D, CColor>{},
                        RegisteredSystems<BenchmarkTestSystem>{}, a_entityCount + 1000, 10000,
                        a_entityCount + 1000, 10000);

  std::vector<size_t> entityIds;
  entityIds.reserve(a_entityCount);
  for (size_t i = 0; i < a_entityCount; ++i) {
    auto entityId = world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                                       CVelocity2D{1.0F, 1.0F});
    entityIds.push_back(entityId);
  }

  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    timer.StartMeasurement();

    for (auto entityId : entityIds) {
      auto& position = world.GetComponent<CPosition2D>(entityId);
      auto& velocity = world.GetComponent<CVelocity2D>(entityId);
      position.x += velocity.x;
      position.y += velocity.y;
    }

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "Component Access",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}

BenchmarkResult BenchmarkForEachQuery(size_t a_entityCount, size_t a_iterations) {
  Scene scene;
  auto [worldId, world] = scene.CreateWorld(
      RegisteredComponents<CPosition2D, CVelocity2D>{}, RegisteredSystems<BenchmarkTestSystem>{},
      a_entityCount + 1000, 10000, a_entityCount + 1000, 10000);

  for (size_t i = 0; i < a_entityCount; ++i) {
    world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                       CVelocity2D{1.0F, 1.0F});
  }

  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    timer.StartMeasurement();

    world.Query<CPosition2D, CVelocity2D>().ForEach(
        [](size_t /*entityId*/, CPosition2D& pos, CVelocity2D& vel) {
          pos.x += vel.x;
          pos.y += vel.y;
        });

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "ForEach Manual",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}

BenchmarkResult BenchmarkParallelQuery(size_t a_entityCount, size_t a_iterations) {
  Scene scene;
  auto [worldId, world] = scene.CreateWorld(
      RegisteredComponents<CPosition2D, CVelocity2D>{}, RegisteredSystems<BenchmarkTestSystem>{},
      a_entityCount + 1000, 10000, a_entityCount + 1000, 10000);

  for (size_t i = 0; i < a_entityCount; ++i) {
    world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                       CVelocity2D{1.0F, 1.0F});
  }

  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    timer.StartMeasurement();

    world.Query<CPosition2D, CVelocity2D>().ForEachParallel(
        [](size_t /*entityId*/, CPosition2D& pos, CVelocity2D& vel) {
          pos.x += vel.x;
          pos.y += vel.y;
        });

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "ForEach Parallel",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}

BenchmarkResult BenchmarkViewsQuery(size_t a_entityCount, size_t a_iterations) {
  Scene scene;
  auto [worldId, world] = scene.CreateWorld(
      RegisteredComponents<CPosition2D, CVelocity2D>{}, RegisteredSystems<BenchmarkTestSystem>{},
      a_entityCount + 1000, 10000, a_entityCount + 1000, 10000);

  // Pre-create entities
  for (size_t i = 0; i < a_entityCount; ++i) {
    world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                       CVelocity2D{1.0F, 1.0F});
  }

  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    timer.StartMeasurement();

    world.Query<CPosition2D, CVelocity2D>().ForEachViews(
        [](size_t /*entityId*/, CPosition2D& pos, CVelocity2D& vel) {
          pos.x += vel.x;
          pos.y += vel.y;
        });

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "ForEach Views",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}

BenchmarkResult BenchmarkSystemExecution(size_t a_entityCount, size_t a_iterations) {
  Scene scene;
  auto [worldId, world] =
      scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D, CTexture2D, CColor>{},
                        RegisteredSystems<BenchmarkTestSystem>{}, a_entityCount + 1000, 10000,
                        a_entityCount + 1000, 10000);

  std::vector<size_t> entityIds;
  entityIds.reserve(a_entityCount);
  for (size_t i = 0; i < a_entityCount; ++i) {
    auto entityId = world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                                       CVelocity2D{1.0F, 1.0F});
    entityIds.push_back(entityId);
  }

  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    timer.StartMeasurement();

    world.Query<CPosition2D, CVelocity2D>().ForEach(
        [](size_t /*entityId*/, CPosition2D& pos, CVelocity2D& vel) {
          pos.x += vel.x * 0.016f;  // Simulate 60 FPS delta time
          pos.y += vel.y * 0.016f;
          vel.x *= 0.999f;          // Slight damping
          vel.y *= 0.999f;
        });

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "System Execution",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}

BenchmarkResult BenchmarkEntityCreation(size_t a_entityCount, size_t a_iterations) {
  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    Scene scene;
    auto [worldId, world] = scene.CreateWorld(
        RegisteredComponents<CPosition2D, CVelocity2D>{}, RegisteredSystems<BenchmarkTestSystem>{},
        a_entityCount + 1000, 10000, a_entityCount + 1000, 10000);

    timer.StartMeasurement();

    for (size_t i = 0; i < a_entityCount; ++i) {
      world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                         CVelocity2D{1.0F, 1.0F});
    }

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "Entity Creation",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}

BenchmarkResult BenchmarkEntityDestruction(size_t a_entityCount, size_t a_iterations) {
  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    Scene scene;
    auto [worldId, world] = scene.CreateWorld(
        RegisteredComponents<CPosition2D, CVelocity2D>{}, RegisteredSystems<BenchmarkTestSystem>{},
        a_entityCount + 1000, 10000, a_entityCount + 1000, 10000);

    // Pre-create entities
    std::vector<size_t> entityIds;
    entityIds.reserve(a_entityCount);
    for (size_t i = 0; i < a_entityCount; ++i) {
      auto entityId = world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                                         CVelocity2D{1.0F, 1.0F});
      entityIds.push_back(entityId);
    }

    timer.StartMeasurement();

    for (auto entityId : entityIds) { world.DestroyEntity(entityId); }

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "Entity Destruction",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}

BenchmarkResult BenchmarkSequentialAccess(size_t a_entityCount, size_t a_iterations) {
  Scene scene;
  auto [worldId, world] = scene.CreateWorld(
      RegisteredComponents<CPosition2D, CVelocity2D>{}, RegisteredSystems<BenchmarkTestSystem>{},
      a_entityCount + 1000, 10000, a_entityCount + 1000, 10000);

  std::vector<size_t> entityIds;
  entityIds.reserve(a_entityCount);
  for (size_t i = 0; i < a_entityCount; ++i) {
    auto entityId = world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                                       CVelocity2D{1.0F, 1.0F});
    entityIds.push_back(entityId);
  }

  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    timer.StartMeasurement();

    for (auto entityId : entityIds) {
      auto& pos = world.GetComponent<CPosition2D>(entityId);
      pos.x += 1.0F;
    }

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "Sequential Access",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}

BenchmarkResult BenchmarkRandomAccess(size_t a_entityCount, size_t a_iterations) {
  Scene scene;
  auto [worldId, world] = scene.CreateWorld(
      RegisteredComponents<CPosition2D, CVelocity2D>{}, RegisteredSystems<BenchmarkTestSystem>{},
      a_entityCount + 1000, 10000, a_entityCount + 1000, 10000);

  std::vector<size_t> entityIds;
  entityIds.reserve(a_entityCount);
  for (size_t i = 0; i < a_entityCount; ++i) {
    auto entityId = world.CreateEntity(CPosition2D{static_cast<float>(i), static_cast<float>(i)},
                                       CVelocity2D{1.0F, 1.0F});
    entityIds.push_back(entityId);
  }

  std::random_device randomDevice;
  std::mt19937       gen(randomDevice());
  std::shuffle(entityIds.begin(), entityIds.end(), gen);

  BenchmarkTimer timer;

  for (size_t iteration = 0; iteration < a_iterations; ++iteration) {
    timer.StartMeasurement();

    for (auto entityId : entityIds) {
      auto& pos = world.GetComponent<CPosition2D>(entityId);
      pos.x += 1.0F;
    }

    timer.StopMeasurement();
  }

  double avgMs = timer.GetAverageMs();
  return {.testName       = "Random Access",
          .averageMs      = avgMs,
          .minMs          = timer.GetMinMs(),
          .maxMs          = timer.GetMaxMs(),
          .entityCount    = a_entityCount,
          .iterations     = a_iterations,
          .theoreticalFps = 1000.0 / avgMs};
}
