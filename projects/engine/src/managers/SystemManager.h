#pragma once

#include "ComponentStorage.h"
#include "managers/EntityManager.h"

template <CStorage S, typename... Sys>
class SystemManager {
  S&                 m_storage;
  EntityManager<S>&  m_entityManager;
  std::tuple<Sys...> m_systems;

 public:
  SystemManager(const SystemManager&)            = delete;
  SystemManager(SystemManager&&)                 = delete;
  SystemManager& operator=(const SystemManager&) = delete;
  SystemManager& operator=(SystemManager&&)      = delete;
  ~SystemManager()                               = default;

  explicit SystemManager(S& a_storage, EntityManager<S>& a_entityManager)
      : m_storage(a_storage), m_entityManager(a_entityManager) {}

  void ExecuteSystems() {
    std::apply([this](auto&... sys) { (sys.PrepareAndExecute(m_storage, m_entityManager), ...); }, m_systems);
  }
};
