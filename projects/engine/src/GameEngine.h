#pragma once

#include <ankerl/unordered_dense.h>

#include <typeindex>

#include "Scene.h"

class GameEngine {
  struct typeid_hash {
    size_t operator()(std::type_index const& a_ti) const noexcept { return a_ti.hash_code(); }
  };

  using SceneMap = ankerl::unordered_dense::map<std::type_index, std::shared_ptr<Scene>, typeid_hash>;

  SceneMap               m_scenes;
  std::shared_ptr<Scene> m_currentScene;

  GameEngine() = default;

 public:
  GameEngine(const GameEngine&)            = delete;
  GameEngine(GameEngine&&)                 = delete;
  GameEngine& operator=(const GameEngine&) = delete;
  GameEngine& operator=(GameEngine&&)      = delete;
  ~GameEngine()                            = default;

  static GameEngine& Get() {
    static GameEngine instance;
    return instance;
  }

  template <DerivedScene S, DerivedComponent... Cs, DerivedSystem... Ss>
  void AddScene(RegisteredComponents<Cs...> a_components, RegisteredSystems<Ss...> a_systems) {
    m_scenes[typeid(S)] = std::make_shared<S>(a_components, a_systems, 100, 100);
    // if current scene is not set, set it to the first scene added
    if (!m_currentScene) { SwitchScene<S>(); }
  }

  template <DerivedScene S>
  void SwitchScene() {
    if (auto iter = m_scenes.find(typeid(S)); iter != m_scenes.end()) {
      if (m_currentScene) { m_currentScene->OnExit(); }

      m_currentScene = iter->second;

      if (!m_currentScene->IsInitialized()) {
        m_currentScene->Initialize();
        m_currentScene->SetInitialized(true);
      }

      m_currentScene->OnEnter();
    } else {
      Log::Get().Error("Attempted to switch to unknown scene. Ignoring.");
    }
  }

  void Update() {
    if (m_currentScene) { m_currentScene->Update(); }
  }

  void Render() {
    if (m_currentScene) { m_currentScene->Render(); }
  }
};
