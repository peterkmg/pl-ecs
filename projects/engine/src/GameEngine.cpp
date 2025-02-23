
#include "GameEngine.h"

#include "util/Logger.h"

// template <RegisteredComponents RC, RegisteredSystems RS>

void GameEngine::ExecuteSystems() {
  for (auto& system : m_systems) { system->Execute(); }
}
void GameEngine::Run() {
  InitWindow(800, 600, "Hello, World!");
  Log::Get()->Trace("Window initialized.");
  SetTargetFPS(60);
  Log::Get()->Trace("FPS set.");

  while (!WindowShouldClose()) {
    Log::Get()->Trace("Entered main game loop.");
    m_entityManager->ManageEntityFlow();
    Log::Get()->Trace("Managed entity flow.");
    ExecuteSystems();
    Log::Get()->Trace("Executed systems.");
  }

  CloseWindow();
}
