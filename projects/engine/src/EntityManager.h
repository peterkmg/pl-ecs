#pragma once

#include <vector>

#include "ecs/Entity.h"

class EntityManager {
  EntityManager() = default;

  std::vector<Entity> m_entities;

 public:
  EntityManager(const EntityManager&)            = delete;  // delete copy constructor
  EntityManager(EntityManager&&)                 = delete;  // delete move constructor
  EntityManager& operator=(const EntityManager&) = delete;  // delete copy assignment
  EntityManager& operator=(EntityManager&&)      = delete;  // delete move assignment
  ~EntityManager()                               = default;

  static EntityManager* Get() {
    static EntityManager instance;
    return &instance;
  }

  std::vector<Entity>& GetEntities() { return m_entities; }
};
