#include "SystemManager.h"

#include <algorithm>
#include <functional>
#include <string_view>
#include <vector>

#include "Scene.h"

void SystemManager::RegisterForUpdate(std::function<void(Scene&)>&& a_updateCallback) {
  m_updateSystems.push_back(std::move(a_updateCallback));
}

void SystemManager::RegisterForRender(std::function<void(Scene&)>&& a_renderCallback) {
  m_renderSystems.push_back(std::move(a_renderCallback));
}

void SystemManager::RegisterForAction(std::string_view                           a_action,
                                      std::function<void(Scene&, ActionState)>&& a_callback) {
  m_scene.Actions().RegisterAction(a_action, std::move(a_callback));
}

void SystemManager::ExecuteUpdateSystems() {
  std::ranges::for_each(m_updateSystems, [&](auto& a_system) { a_system(m_scene); });
}

void SystemManager::ExecuteRenderSystems() {
  std::ranges::for_each(m_renderSystems, [&](auto& a_system) { a_system(m_scene); });
}
