#pragma once

#include <ankerl/unordered_dense.h>

#include <algorithm>
#include <functional>
#include <string_view>

class GameEngine;

enum ActionState : u8_t {
  BEGIN,
  END,
};

struct Action {
  std::string_view action;
  ActionState      state;
};

class ActionManager {
  GameEngine& m_engine;

  ankerl::unordered_dense::map<std::string_view, std::vector<std::function<void(GameEngine&, ActionState)>>>
      m_callbacks;

 public:
  ActionManager(const ActionManager&)            = delete;
  ActionManager(ActionManager&&)                 = delete;
  ActionManager& operator=(const ActionManager&) = delete;
  ActionManager& operator=(ActionManager&&)      = delete;
  ~ActionManager()                               = default;

  explicit ActionManager(GameEngine& a_engine) : m_engine(a_engine) {}

  void RegisterAction(std::string_view a_action, std::function<void(GameEngine&, ActionState)>&& a_callback) {
    if (m_callbacks.find(a_action) == m_callbacks.end()) {
      m_callbacks[a_action] = std::vector<std::function<void(GameEngine&, ActionState)>>();
    }

    m_callbacks[a_action].push_back(std::move(a_callback));
  }

  void TriggerAction(std::string_view a_action, ActionState a_state) {
    if (auto iter = m_callbacks.find(a_action); iter != m_callbacks.end()) {
      std::ranges::for_each(iter->second,
                            [this, &a_state](auto& a_callback) { a_callback(m_engine, a_state); });
    }
  }
};
