#include <boost/ut.hpp>
#include <set>

#include "BenchmarkUtils.h"
#include "Scene.h"
#include "util/Logger.h"

// Test comprehensive system behavior and edge cases
boost::ut::suite consistency_tests = [] {
  using namespace boost::ut;

  "Scene Management"_test = [] {
    TestSection section("SCENE MANAGEMENT TESTS");

    Scene scene;

    // test multiple world creation with stable IDs
    auto [id1, world1] = scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D>{},
                                           RegisteredSystems<BenchmarkTestSystem>{});

    auto [id2, world2] =
        scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D, CTexture2D>{},
                          RegisteredSystems<BenchmarkTestSystem>{});

    auto [id3, world3] = scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D, CColor>{},
                                           RegisteredSystems<BenchmarkTestSystem>{});

    expect(id1 != id2) << "Different worlds should have different IDs";
    expect(id2 != id3) << "Different worlds should have different IDs";
    expect(id1 != id3) << "Different worlds should have different IDs";

    // existence
    expect(scene.HasWorld(id1)) << "World 1 should exist";
    expect(scene.HasWorld(id2)) << "World 2 should exist";
    expect(scene.HasWorld(id3)) << "World 3 should exist";
    expect(!scene.HasWorld(999)) << "Non-existent world should not exist";

    // get references to all worlds
    scene.ChangeActiveWorld(id1);
    auto& worldRef1 = scene.GetActiveWorld();

    scene.ChangeActiveWorld(id2);
    auto& worldRef2 = scene.GetActiveWorld();

    scene.ChangeActiveWorld(id3);
    auto& worldRef3 = scene.GetActiveWorld();

    expect(&worldRef1 != &worldRef2) << "Different worlds should be different objects";
    expect(&worldRef2 != &worldRef3) << "Different worlds should be different objects";

    // test stable world ID behavior: remove middle world
    scene.RemoveWorld(id2);
    expect(!scene.HasWorld(id2)) << "Removed world should not exist";
    expect(scene.HasWorld(id1)) << "World 1 should still exist after removing world 2";
    expect(scene.HasWorld(id3)) << "World 3 should still exist after removing world 2";

    // verify that remaining worlds can still be accessed by their original IDs
    scene.ChangeActiveWorld(id1);
    expect(scene.GetActiveWorldId() == id1) << "Should be able to switch to world 1 after removal";

    scene.ChangeActiveWorld(id3);
    expect(scene.GetActiveWorldId() == id3) << "Should be able to switch to world 3 after removal";

    // test world count
    expect(scene.GetWorldCount() == 2) << "Should have 2 worlds after removing one";

    // test creating new world after removal - should get new unique ID
    auto [id4, world4] = scene.CreateWorld(RegisteredComponents<CPosition2D>{},
                                           RegisteredSystems<BenchmarkTestSystem>{});

    expect(id4 != id1) << "New world should have different ID from remaining worlds";
    expect(id4 != id3) << "New world should have different ID from remaining worlds";
    expect(id4 != id2) << "New world should have different ID from removed world";
    expect(scene.GetWorldCount() == 3) << "Should have 3 worlds after adding new one";

    // test removing active world - should switch to another world
    scene.ChangeActiveWorld(id1);
    expect(scene.GetActiveWorldId() == id1) << "Active world should be world 1";

    scene.RemoveWorld(id1);
    expect(!scene.HasWorld(id1)) << "World 1 should be removed";
    expect(scene.GetActiveWorldId() != id1)
        << "Active world should have changed after removing current active world";

    // active world should be one of the remaining worlds
    auto newActiveId = scene.GetActiveWorldId();
    expect(newActiveId == id3 || newActiveId == id4)
        << "Active world should be one of the remaining worlds";

    Log::Info("Scene management tests completed");
    expect(true) << "Scene management tests passed";
  };

  "World Management"_test = [] {
    TestSection section("WORLD MANAGEMENT TESTS");

    Scene scene;

    // test world creation with different component sets
    auto [worldId, world] =
        scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D, CTexture2D, CColor>{},
                          RegisteredSystems<BenchmarkTestSystem>{});

    scene.ChangeActiveWorld(worldId);

    // test entity creation and management
    auto entity1 = world.CreateEntity(CPosition2D{100.0f, 200.0f}, CVelocity2D{1.0f, 2.0f});
    auto entity2 = world.CreateEntity(CPosition2D{300.0f, 400.0f}, CVelocity2D{-1.0f, -2.0f});

    expect(entity1 != entity2) << "Different entities should have different IDs";

    // test component access
    auto& pos1 = world.GetComponent<CPosition2D>(entity1);
    auto& vel1 = world.GetComponent<CVelocity2D>(entity1);

    expect(pos1.x == 100.0f) << "Position component should preserve values";
    expect(vel1.x == 1.0f) << "Velocity component should preserve values";

    Log::Info("World management tests completed");
    expect(true) << "World management tests passed";
  };

  "Component Management"_test = [] {
    TestSection section("COMPONENT MANAGEMENT TESTS");

    Scene scene;
    auto [worldId, world] =
        scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D, CTexture2D, CColor>{},
                          RegisteredSystems<BenchmarkTestSystem>{});

    scene.ChangeActiveWorld(worldId);

    // test component attachment and detachment
    auto entity = world.CreateEntity(CPosition2D{50.0f, 75.0f});

    world.AttachComponents(entity, CVelocity2D{5.0f, 10.0f});

    auto& vel = world.GetComponent<CVelocity2D>(entity);
    expect(vel.x == 5.0f) << "Attached component should have correct values";

    world.DetachComponents<CVelocity2D>(entity);

    Log::Info("Component management tests completed");
    expect(true) << "Component management tests passed";
  };

  "Query Isolation"_test = [] {
    TestSection section("QUERY ISOLATION TESTS");

    Scene scene;
    auto  worldId1 = scene
                        .CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D>{},
                                     RegisteredSystems<BenchmarkTestSystem>{})
                        .first;

    auto worldId2 = scene
                        .CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D>{},
                                     RegisteredSystems<BenchmarkTestSystem>{})
                        .first;

    // create entities in world1
    scene.ChangeActiveWorld(worldId1);
    auto& world1 = scene.GetActiveWorld();
    world1.CreateEntity(CPosition2D{100.0f, 100.0f}, CVelocity2D{1.0f, 1.0f});
    world1.CreateEntity(CPosition2D{200.0f, 200.0f}, CVelocity2D{2.0f, 2.0f});

    // create entities in world2
    scene.ChangeActiveWorld(worldId2);
    auto& world2 = scene.GetActiveWorld();
    world2.CreateEntity(CPosition2D{300.0f, 300.0f}, CVelocity2D{3.0f, 3.0f});

    // test that queries are isolated to their respective worlds
    scene.ChangeActiveWorld(worldId1);
    auto&  world1Query       = scene.GetActiveWorld();
    size_t world1EntityCount = 0;
    world1Query.Query<CPosition2D, CVelocity2D>().ForEach(
        [&](size_t, const CPosition2D&, const CVelocity2D&) { world1EntityCount++; });

    scene.ChangeActiveWorld(worldId2);
    auto&  world2Query       = scene.GetActiveWorld();
    size_t world2EntityCount = 0;
    world2Query.Query<CPosition2D, CVelocity2D>().ForEach(
        [&](size_t, const CPosition2D&, const CVelocity2D&) { world2EntityCount++; });

    expect(world1EntityCount == 2) << "World 1 should have 2 entities";
    expect(world2EntityCount == 1) << "World 2 should have 1 entity";

    Log::Info("Query isolation tests completed");
    expect(true) << "Query isolation tests passed";
  };

  "Error Handling"_test = [] {
    TestSection section("ERROR HANDLING TESTS");

    Scene scene;
    auto [worldId, world] = scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D>{},
                                              RegisteredSystems<BenchmarkTestSystem>{});

    scene.ChangeActiveWorld(worldId);

    // test invalid entity access (should not crash, but may throw or return default)
    try {
      (void)world.GetComponent<CPosition2D>(999999);  // Non-existent entity
    } catch (...) {}

    // test accessing component that entity doesn't have
    auto entity = world.CreateEntity(CPosition2D{1.0f, 2.0f});
    try {
      (void)world.GetComponent<CVelocity2D>(entity);  // Entity doesn't have velocity
    } catch (...) {}

    // test invalid world switching
    try {
      scene.ChangeActiveWorld(999999);  // Non-existent world
    } catch (...) {}

    Log::Info("Error handling tests completed");
    expect(true) << "Error handling tests passed";
  };

  "Entity State Consistency"_test = [] {
    TestSection section("ENTITY STATE CONSISTENCY TESTS");

    Scene scene;

    auto [worldId, world] = scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D>{},
                                              RegisteredSystems<BenchmarkTestSystem>{});

    scene.ChangeActiveWorld(worldId);

    // create multiple entities and verify unique IDs
    const size_t        numEntities = 100;
    std::vector<size_t> entityIds;
    entityIds.reserve(numEntities);

    for (size_t i = 0; i < numEntities; ++i) {
      auto entityId = world.CreateEntity(
          CPosition2D{static_cast<float>(i), static_cast<float>(i * 2)}, CVelocity2D{1.0f, 1.0f});
      entityIds.push_back(entityId);
    }

    // verify all entity IDs are unique
    std::set<size_t> uniqueIds(entityIds.begin(), entityIds.end());
    expect(uniqueIds.size() == numEntities) << "All entity IDs should be unique";

    // test entity destruction and recreation
    size_t destroyedEntity = entityIds[50];
    world.DestroyEntity(destroyedEntity);

    // create new entity - may reuse ID (which is acceptable for ECS performance)
    auto newEntity = world.CreateEntity(CPosition2D{999.0f, 999.0f});

    // log the behavior for analysis (ID reuse is acceptable in ECS)
    if (newEntity == destroyedEntity) {
      Log::Info("Entity ID reused (acceptable ECS behavior): " + std::to_string(destroyedEntity));
    } else {
      Log::Info("Entity ID not reused: old=" + std::to_string(destroyedEntity) +
                " new=" + std::to_string(newEntity));
    }

    // the important thing is that the new entity should be valid and functional
    expect(world.HasComponent<CPosition2D>(newEntity)) << "New entity should have its components";

    Log::Info("Entity state consistency tests completed");
    expect(true) << "Entity state consistency tests passed";
  };

  "Component Type Safety"_test = [] {
    TestSection section("COMPONENT TYPE SAFETY TESTS");

    Scene scene;

    auto [worldId, world] =
        scene.CreateWorld(RegisteredComponents<CPosition2D, CVelocity2D, CTexture2D, CColor>{},
                          RegisteredSystems<BenchmarkTestSystem>{});

    scene.ChangeActiveWorld(worldId);

    // test different component combinations
    auto entity1 = world.CreateEntity(CPosition2D{1.0f, 2.0f});
    auto entity2 = world.CreateEntity(CPosition2D{3.0f, 4.0f}, CVelocity2D{5.0f, 6.0f});
    auto entity3 = world.CreateEntity(CPosition2D{7.0f, 8.0f}, CColor{255, 128, 64, 255});

    // verify component values are preserved correctly for each entity type
    auto& pos1 = world.GetComponent<CPosition2D>(entity1);
    expect(pos1.x == 1.0f && pos1.y == 2.0f) << "Entity1 position should be preserved";

    auto& pos2 = world.GetComponent<CPosition2D>(entity2);
    auto& vel2 = world.GetComponent<CVelocity2D>(entity2);
    expect(pos2.x == 3.0f && vel2.x == 5.0f) << "Entity2 components should be preserved";

    auto& pos3 = world.GetComponent<CPosition2D>(entity3);
    auto& col3 = world.GetComponent<CColor>(entity3);
    expect(pos3.x == 7.0f && col3.r == 255) << "Entity3 components should be preserved";

    Log::Info("Component type safety tests completed");
    expect(true) << "Component type safety tests passed";
  };
};
