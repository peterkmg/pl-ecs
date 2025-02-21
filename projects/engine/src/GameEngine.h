#pragma once

#include "ComponentRegistry.h"
#include "SystemRegistry.h"
#include "config/EngineDefaults.h"

template <RegisteredComponents RC, RegisteredSystems RS>
class GameEngine {
  bool               m_isInitialized = false;
  EngineWindowConfig m_winConfig;

  RC::EngineComponentsStorage m_storage;

 public:
  explicit GameEngine(RC& a_components, RS& a_systems) {}
  GameEngine(const GameEngine&)            = delete;  // delete copy constructor
  GameEngine(GameEngine&&)                 = delete;  // delete move constructor
  GameEngine& operator=(const GameEngine&) = delete;  // delete copy assignment
  GameEngine& operator=(GameEngine&&)      = delete;  // delete move assignment
  ~GameEngine()                            = default;

  static GameEngine* Get();

  EngineWindowConfig& GetWindowConfig() { return m_winConfig; }

  void Run();
};
