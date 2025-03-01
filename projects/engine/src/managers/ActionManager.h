#pragma once

#include <ankerl/unordered_dense.h>

#include <algorithm>
#include <functional>
#include <string_view>

class Scene;

enum ActionState : u8_t {
  BEGIN,
  END,
};

class ActionManager {
  Scene& m_scene;

  ankerl::unordered_dense::map<std::string_view, std::vector<std::function<void(Scene&, ActionState)>>>
      m_callbacks;

 public:
  ActionManager(const ActionManager&)            = delete;
  ActionManager(ActionManager&&)                 = delete;
  ActionManager& operator=(const ActionManager&) = delete;
  ActionManager& operator=(ActionManager&&)      = delete;
  ~ActionManager()                               = default;

  explicit ActionManager(Scene& a_scene) : m_scene(a_scene) {}

  void RegisterAction(std::string_view a_action, std::function<void(Scene&, ActionState)>&& a_callback) {
    if (m_callbacks.find(a_action) == m_callbacks.end()) {
      m_callbacks[a_action] = std::vector<std::function<void(Scene&, ActionState)>>();
    }

    m_callbacks[a_action].push_back(std::move(a_callback));
  }

  void TriggerAction(std::string_view a_action, ActionState a_state) {
    if (auto iter = m_callbacks.find(a_action); iter != m_callbacks.end()) {
      std::ranges::for_each(iter->second,
                            [this, &a_state](auto& a_callback) { a_callback(m_scene, a_state); });
    }
  }
};
