#include "SystemManager.h"

#include <algorithm>
#include <functional>
#include <string_view>
#include <vector>

#include "Scene.h"

void SystemManager::RegisterForUpdate(void (*a_updateCallback)(Scene&)) {
  m_updateSystems.push_back(a_updateCallback);
}

void SystemManager::RegisterForRender(void (*a_renderCallback)(Scene&)) {
  m_renderSystems.push_back(a_renderCallback);
}

void SystemManager::RegisterForAction(std::string_view a_action, void (*a_callback)(Scene&, ActionState)) {
  m_scene.Actions().RegisterAction(a_action, a_callback);
}

void SystemManager::ExecuteUpdateSystems() {
  std::ranges::for_each(m_updateSystems, [&](auto& a_system) { a_system(m_scene); });
}

void SystemManager::ExecuteRenderSystems() {
  std::ranges::for_each(m_renderSystems, [&](auto& a_system) { a_system(m_scene); });
}
