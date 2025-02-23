#pragma once

#include <optional>
#include <tuple>
#include <vector>

#include "ecs/Component.h"

class IComponentStorage {
  // Relevant talk: https://www.youtube.com/watch?v=b9hNKFj5R3Y w/slides:
  // https://docs.google.com/presentation/d/1PbCH2IRg8lW08JlUz-xQEQjTo_Fr5n9QZOTEjGqZnuU/edit#slide=id.g28b85a8e32b_0_1213slides

 public:
  IComponentStorage()                                    = default;
  IComponentStorage(const IComponentStorage&)            = delete;
  IComponentStorage(IComponentStorage&&)                 = delete;
  IComponentStorage& operator=(const IComponentStorage&) = delete;
  IComponentStorage& operator=(IComponentStorage&&)      = delete;
  virtual ~IComponentStorage()                           = default;
};

template <DerivedComponent... DC>
class ComponentStorage : public IComponentStorage {
  // vector wrapper to tag vectors with component types for tuple expansion
  template <typename T>
  struct SparseVector {
    std::vector<size_t> vec;  // NOLINT (cppcoreguidelines-non-private-member-variables-in-classes)
    SparseVector() = default;
    explicit SparseVector(const size_t a_capacity, const size_t a_defaultValue = 0)
        : vec(a_capacity, a_defaultValue) {}
  };

  // dense storage - one vector per component type, holding actual data
  std::tuple<std::vector<DC>...> m_dense;
  // sparse vectors of indices - map entity id to component's id for each vector (or -1 if no component)
  std::tuple<SparseVector<DC>...> m_sparse;
  // sparse vectors of reverse indices - map dense index back to entity id
  std::tuple<SparseVector<DC>...> m_reverse;

  size_t m_sizeIncrement;

 public:
  explicit ComponentStorage(const size_t a_capacity, const size_t a_sizeIncrement)
      : m_sizeIncrement(a_sizeIncrement), m_sparse(SparseVector<DC>(a_capacity, -1)...) {
    // reserve space in all vectors to avoid frequent resizing, keep in mind sparse arrays would grow faster
    (std::get<std::vector<DC>>(m_dense).reserve(a_capacity), ...);
    (std::get<SparseVector<DC>>(m_reverse).vec.reserve(a_capacity), ...);
  }

  template <DerivedComponent C>
  void AttachComponent(const uint32_t a_entityId, C&& a_component) {
    // use dense array/sparse index to store components
    auto& dense   = std::get<std::vector<C>>(m_dense);
    auto& sparse  = std::get<SparseVector<C>>(m_sparse).vec;
    auto& reverse = std::get<SparseVector<C>>(m_reverse).vec;

    // check if needs resizing
    if (a_entityId >= sparse.size()) { sparse.resize(a_entityId + m_sizeIncrement, static_cast<size_t>(-1)); }

    if (sparse[a_entityId] == static_cast<size_t>(-1)) {  // no component yet
      // first check if either dense or reverse need resizing
      if (dense.size() >= dense.capacity()) { dense.reserve(dense.capacity() + m_sizeIncrement); }
      if (reverse.size() >= reverse.capacity()) { reverse.reserve(reverse.capacity() + m_sizeIncrement); }

      // dense.size() is the next index to use
      sparse[a_entityId] = dense.size();
      dense.push_back(std::forward<C>(a_component));
      reverse.push_back(a_entityId);
    } else {  // already has component -> overwrite it
      dense[sparse[a_entityId]] = std::forward<C>(a_component);
    }
  }

  // Check if an entity has a component
  template <DerivedComponent C>
  [[nodiscard]] bool HasComponent(size_t a_entityId) const {
    const auto& sparse = std::get<SparseVector<C>>(m_sparse).vec;
    return a_entityId < sparse.size() && sparse[a_entityId] >= 0;
  }

  template <DerivedComponent C>
  void DetachComponent(const size_t a_entityId) {
    auto& sparse = std::get<SparseVector<C>>(m_sparse).vec;

    if (!HasComponent<C>(a_entityId)) { return; }

    auto& dense   = std::get<std::vector<std::optional<C>>>(m_dense);
    auto& reverse = std::get<SparseVector<C>>(m_reverse).vec;

    // swap with the last element and pop_back for both dense and reverse
    std::swap(dense[sparse[a_entityId]], dense.back());
    std::swap(reverse[sparse[a_entityId]], reverse.back());
    dense.pop_back();
    reverse.pop_back();

    sparse[a_entityId] = static_cast<size_t>(-1);  // mark as empty
  }

  template <DerivedComponent... C>
  [[nodiscard]] bool HasComponents(size_t a_entityId) const {
    return (HasComponent<C>(a_entityId) && ...);
  }

  template <DerivedComponent C>
  [[nodiscard]] C& GetComponent(size_t a_entityId) {
    return std::get<std::vector<C>>(m_dense)[std::get<SparseVector<C>>(m_sparse).vec[a_entityId]];
  }

  template <DerivedComponent C>
  [[nodiscard]] const C& GetComponent(size_t a_entityId) const {
    return std::get<std::vector<C>>(m_dense)[std::get<SparseVector<C>>(m_sparse).vec[a_entityId]];
  }

  using StoredComponentsTuple = std::tuple<DC...>;
};

template <typename T>
concept CStorage = requires { typename T::StoredComponentsTuple; } && IsInstantiationOf<T, ComponentStorage>;
