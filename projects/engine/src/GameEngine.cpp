
#include "GameEngine.h"

// template <RegisteredComponents RC, RegisteredSystems RS>
template <RegisteredComponents RC, RegisteredSystems RS>
void GameEngine<RC, RS>::Run() {
  {
    if (!m_isInitialized) { Log::Get()->Critical("Attempted to run uninitialized engine."); }

    InitWindow(m_winConfig.windowWidth, m_winConfig.windowHeight, m_winConfig.windowTitle.c_str());
    SetTargetFPS(m_winConfig.fps);

    while (!WindowShouldClose()) {
      BeginDrawing();
      ClearBackground(RAYWHITE);
      DrawText("Hello, World!", 10, 10, 20, DARKGRAY);
      EndDrawing();
    }

    CloseWindow();
  }
}
