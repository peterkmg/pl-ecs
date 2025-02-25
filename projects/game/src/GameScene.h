// #pragma once
// #include <managers/SceneManager.h>
// class GameScene : public Scene {

// public:
//   explicit GameScene(GameEngine& a_engine) : m_engine(a_engine) {
//       MeshComponent groundMesh;
//       groundMesh.mesh = GenMeshPlane(10.0f, 10.0f, 1, 1);
//       groundMesh.color = GRAY;
//       entityManager.CreateEntity(Position3D{0.0f, -1.0f, 0.0f}, groundMesh, SceneTag{"Game"});

//       MeshComponent cubeMesh1;
//       cubeMesh1.mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
//       cubeMesh1.color = BLUE;
//       entityManager.CreateEntity(Position3D{1.0f, 0.0f, 1.0f}, cubeMesh1, SceneTag{"Game"});

//       MeshComponent cubeMesh2;
//       cubeMesh2.mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
//       cubeMesh2.color = GREEN;
//       entityManager.CreateEntity(Position3D{-1.0f, 0.0f, -1.0f}, cubeMesh2, SceneTag{"Game"});

//       MeshComponent playerMesh;
//       playerMesh.mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
//       entityManager.CreateEntity(Position3D{0.0f, 0.0f, 0.0f}, Velocity3D{0.0f, 0.0f, 0.0f}, playerMesh,
//       SceneTag{"Game"});
//   }

//   void Update() override {
//       Log::Trace("GameScene Update");
//   }

//   void OnEnter() override {
//       Log::Info("Entered Game Scene");
//   }

//   void OnExit() override {
//       Log::Info("Exited Game Scene");
//   }
// };
