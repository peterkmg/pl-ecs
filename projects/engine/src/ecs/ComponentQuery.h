#pragma once

#include <execution>
#include <ranges>
#include <utility>
#include <vector>

#include "Component.h"
#include "ComponentArrays.h"
#include "managers/ComponentManager.h"
#include "managers/EntityManager.h"

template <DerivedComponent... Components>
class ComponentQuery {
  ComponentArrays<Components...> m_arrays;

  // should be safe, because Query has shorter lifetime than EntityManager
  // NOLINTNEXTLINE (cppcoreguidelines-avoid-const-or-ref-data-members)
  const EntityManager& m_entityManager;

 public:
  ComponentQuery(const EntityManager& entityManager, ComponentManager& componentManager)
      : m_arrays(componentManager), m_entityManager(entityManager) {}

  ComponentQuery(const ComponentQuery&)            = delete;
  ComponentQuery& operator=(const ComponentQuery&) = delete;
  ComponentQuery(ComponentQuery&&)                 = default;
  ComponentQuery& operator=(ComponentQuery&&)      = default;
  ~ComponentQuery()                                = default;

  template <typename Func>
  void ForEachParallel(Func&& func) {
    std::vector<size_t> validEntities;  // store filtered entities
    validEntities.reserve(m_entityManager.GetMaxId() + 1);

    for (auto entityId : m_entityManager.GetActiveEntities()) {
      if (m_arrays.HasAllComponents(entityId)) { validEntities.push_back(entityId); }
    }

    std::for_each(
        std::execution::par_unseq, validEntities.begin(), validEntities.end(), [&](size_t entityId) {
          std::forward<Func>(func)(entityId, m_arrays.template GetComponent<Components>(entityId)...);
        });
  }

  template <typename Func>
  void ForEachSequentialViews(Func&& func) {
    auto matchingEntities = m_entityManager.GetActiveEntities() | std::views::filter([this](size_t entityId) {
                              return m_arrays.HasAllComponents(entityId);
                            });

    for (auto entityId : matchingEntities) {
      std::forward<Func>(func)(entityId, m_arrays.template GetComponent<Components>(entityId)...);
    }
  }

  template <typename Func>
  void ForEachParallelViews(Func&& func) {
    auto matchingEntities = m_entityManager.GetActiveEntities() | std::views::filter([this](size_t entityId) {
                              return m_arrays.HasAllComponents(entityId);
                            });

    // TODO(pk): this has to improve, still not ideal

    std::vector<size_t> entityVector;
    entityVector.reserve(std::min(m_entityManager.GetMaxId() + 1, static_cast<size_t>(50000)));

    std::ranges::copy(matchingEntities, std::back_inserter(entityVector));

    std::for_each(std::execution::par_unseq, entityVector.begin(), entityVector.end(), [&](size_t entityId) {
      std::forward<Func>(func)(entityId, m_arrays.template GetComponent<Components>(entityId)...);
    });
  }

  template <typename Func>
  void ForEachSequential(Func&& func) {
    for (auto entityId : m_entityManager.GetActiveEntities()) {
      if (!m_arrays.HasAllComponents(entityId)) { continue; }
      std::forward<Func>(func)(entityId, m_arrays.template GetComponent<Components>(entityId)...);
    }
  }

  template <typename Func>
  void ForEachManual(Func&& func) {
    const auto&  active = m_entityManager.GetActiveEntitiesVector();
    const size_t maxId  = m_entityManager.GetMaxId();

    for (size_t entityId = 0; entityId <= maxId; ++entityId) {
      if (!active[entityId] || !m_arrays.HasAllComponents(entityId)) { continue; }
      std::forward<Func>(func)(entityId, m_arrays.template GetComponent<Components>(entityId)...);
    }
  }

  [[nodiscard]] size_t Count() const {
    size_t count = 0;
    for (auto entityId : m_entityManager.GetActiveEntities()) {
      if (m_arrays.HasAllComponents(entityId)) { ++count; }
    }

    return count;
  }
};
