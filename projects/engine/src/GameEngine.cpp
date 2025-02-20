
#include "GameEngine.h"

GameEngine* GameEngine::Get() {
  static GameEngine instance;
  return &instance;
}

void GameEngine::Initialize(const EngineWindowConfig& a_winConfig, const EngineLogConfig& a_logConfig) {
  m_winConfig = a_winConfig;
  m_logConfig = a_logConfig;

  m_isInitialized = true;

  Log::Get()->Trace("Engine initialized.");
}

void GameEngine::Run() {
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
