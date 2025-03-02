#pragma once

#include <ankerl/unordered_dense.h>

#include <algorithm>
#include <string_view>

class Scene;

enum ActionState : u8_t {
  BEGIN,
  END,
};

class ActionManager {
  Scene& m_scene;

  ankerl::unordered_dense::map<std::string_view, std::vector<void (*)(Scene&, ActionState)>> m_callbacks;

 public:
  ActionManager(const ActionManager&)            = delete;
  ActionManager(ActionManager&&)                 = delete;
  ActionManager& operator=(const ActionManager&) = delete;
  ActionManager& operator=(ActionManager&&)      = delete;
  ~ActionManager()                               = default;

  explicit ActionManager(Scene& a_scene) : m_scene(a_scene) {}

  void RegisterAction(std::string_view a_action, void (*a_callback)(Scene&, ActionState)) {
    if (!m_callbacks.contains(a_action)) {
      m_callbacks[a_action] = std::vector<void (*)(Scene&, ActionState)>();
    }

    m_callbacks[a_action].push_back(a_callback);
  }

  void TriggerAction(std::string_view a_action, ActionState a_state) {
    if (auto iter = m_callbacks.find(a_action); iter != m_callbacks.end()) {
      std::ranges::for_each(iter->second,
                            [this, &a_state](auto& a_callback) { a_callback(m_scene, a_state); });
    }
  }
};
