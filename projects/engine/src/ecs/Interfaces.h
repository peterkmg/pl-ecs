#pragma once

#include <utility>

class IComponentStorage {};

template <class Derived>
class IEntityManager {
  friend Derived;
  IEntityManager() = default;

 public:
  template <typename C>
  void AttachComponent(size_t a_entityId, C&& a_component) {
    static_cast<Derived*>(this)->AttachComponent(a_entityId, std::forward<C>(a_component));
  }

  template <typename... C>
  void AttachComponents(size_t a_entityId, C&&... a_components) {
    (AttachComponent(a_entityId, std::forward<C>(a_components)), ...);
  }

  template <typename C>
  void DetachComponent(size_t a_entityId) {
    static_cast<Derived*>(this)->DetachComponent(a_entityId);
  }

  template <typename... C>
  void DetachComponents(size_t a_entityId) {
    (DetachComponent<C>(a_entityId), ...);
  }
};
