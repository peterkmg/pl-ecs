#pragma once
#include <any>
#include <stdexcept>
#include <typeinfo>
#include <vector>

#include "ecs/Component.h"

class IComponentStorage {
 public:
  IComponentStorage(const IComponentStorage&)            = delete;
  IComponentStorage(IComponentStorage&&)                 = delete;
  IComponentStorage& operator=(const IComponentStorage&) = delete;
  IComponentStorage& operator=(IComponentStorage&&)      = delete;
  virtual ~IComponentStorage()                           = default;

  template <DerivedComponent C>
  std::vector<C>& GetComponents() {
    auto* ptr = std::any_cast<std::vector<C>>(&GetComponentContainer(typeid(C)));
    if (!ptr) { throw std::runtime_error("Component type not registered"); }
    return *ptr;
  }

 protected:
  virtual std::any& GetComponentContainer(const std::type_info& type) = 0;
};
