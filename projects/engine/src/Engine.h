#pragma once

#include <memory>
#include <typeindex>

#include "Scene.h"
#include "util/Logger.h"

class Engine {
  using scene_map_t =
      ankerl::unordered_dense::map<std::type_index, std::shared_ptr<Scene>, typeid_hash>;

  scene_map_t     m_scenes;
  std::type_index m_activeSceneType = typeid(void);

  Engine() = default;

 public:
  Engine(const Engine&)            = delete;
  Engine(Engine&&)                 = delete;
  Engine& operator=(const Engine&) = delete;
  Engine& operator=(Engine&&)      = delete;
  ~Engine()                        = default;

  static Engine& Get() {
    static Engine instance;
    return instance;
  }

  void Update() {
    if (m_activeSceneType == typeid(void)) { return; }

    if (auto iter = m_scenes.find(m_activeSceneType); iter != m_scenes.end()) {
      iter->second->ExecuteFlow();
    } else {
      Log::Error("Active scene type not found in scene map, resetting active scene");
      m_activeSceneType = typeid(void);
    }
  }

  template <DerivedScene S>
  std::shared_ptr<S> AddScene() {
    auto scene = std::make_shared<S>();
    scene->OnConstruction();
    m_scenes[typeid(S)] = scene;  // keep a strong reference in both map and return value
    return scene;
  }

  template <DerivedScene S>
  void RemoveScene() {
    if (auto iter = m_scenes.find(typeid(S)); iter != m_scenes.end()) {
      iter->second->OnDestruction();
      m_scenes.erase(iter);
      return;
    }

    Log::Error("Attempted to remove unknown scene type.");
  }

  template <DerivedScene S>
  void SwitchScene() {
    if (auto iter = m_scenes.find(typeid(S)); iter != m_scenes.end()) {
      // check if there is a scene running
      if (m_activeSceneType != typeid(void)) {
        // call relevant scene methods
        auto current = m_scenes[m_activeSceneType];
        if (current) { current->OnExit(); }
      }

      m_activeSceneType = typeid(S);
      auto scene        = iter->second;
      if (!scene->m_isInitialized) {
        scene->Initialize();
        scene->m_isInitialized = true;
      } else {
        scene->OnEnter();
      }

      return;
    }

    Log::Error("Attempted to switch to unknown scene. Ignoring.");
  }

  template <DerivedScene S>
  [[nodiscard]] std::shared_ptr<S> GetScene() {
    if (auto iter = m_scenes.find(typeid(S)); iter != m_scenes.end()) {
      return std::static_pointer_cast<S>(iter->second);
    }

    Log::Error("Attempted to retrieve unknown scene type.");
    return nullptr;
  }
};
