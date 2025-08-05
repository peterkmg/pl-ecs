#pragma once
#include <cstddef>
#include <cstring>  // for memmove
#include <optional>
#include <vector>

#include "Component.h"
#include "util/GeneralConcepts.h"

// Relevant talk: https://www.youtube.com/watch?v=b9hNKFj5R3Y w/slides:
// https://docs.google.com/presentation/d/1PbCH2IRg8lW08JlUz-xQEQjTo_Fr5n9QZOTEjGqZnuU/edit#slide=id.g28b85a8e32b_0_1213slides

class ComponentPool {
  size_t                             m_componentSize;    // size of one component instance in bytes
  size_t                             m_denseIncrement;   // growth step for both sparse and dense
  size_t                             m_sparseIncrement;  // growth step for both sparse and dense
  size_t                             m_nextIndex{};      // next free index in m_dense
  std::vector<std::byte>             m_dense;            // contiguous storage for components
  std::vector<std::optional<size_t>> m_sparse;           // entity id -> dense index
  std::vector<size_t>                m_reverse;          // dense index -> entity ID
  void (*m_destroy)(void*);                              // destructor function pointer for component cleanup
  void (*m_moveConstruct)(void*, void*);                 // move constructor function pointer
  // can use std::function<void(void*)> instead, but it has larger (possibly even heap) footprint

 public:
  ComponentPool(const ComponentPool&)            = delete;
  ComponentPool& operator=(const ComponentPool&) = delete;
  ComponentPool& operator=(ComponentPool&&)      = delete;

  // Storage's vector requires pool to be movable, and we can't use array or tuple there
  // so we define the move constructor, but it isn't suppose to ever trigger
  // if needed this can be made
  ComponentPool(ComponentPool&& other) noexcept
      : m_componentSize(other.m_componentSize),
        m_denseIncrement(other.m_denseIncrement),
        m_sparseIncrement(other.m_sparseIncrement),
        m_nextIndex(other.m_nextIndex),
        m_dense(std::move(other.m_dense)),
        m_sparse(std::move(other.m_sparse)),
        m_reverse(std::move(other.m_reverse)),
        m_destroy(other.m_destroy),
        m_moveConstruct(other.m_moveConstruct) {
    other.m_nextIndex = 0;
    other.m_destroy   = nullptr;
    other.m_moveConstruct = nullptr;
  }

  template <DerivedComponent C>
  explicit ComponentPool(tag_t<C> /*unused*/, size_t a_initialCapacity, size_t a_resizeIncrement)
      : m_componentSize(sizeof(C)),
        m_denseIncrement(a_resizeIncrement * m_componentSize),
        m_sparseIncrement(a_resizeIncrement),
        m_sparse(a_initialCapacity, std::nullopt),
        m_destroy([](void* ptr) { static_cast<C*>(ptr)->~C(); }),
        m_moveConstruct([](void* dst, void* src) {
          new (dst) C(std::move(*static_cast<C*>(src)));
        }) {
    // allocate enough space for initial capacity
    m_dense.reserve(m_componentSize * a_initialCapacity);
    m_reverse.reserve(a_initialCapacity);
  }

  ~ComponentPool() {
    // cleanup all stored components
    for (size_t i = 0; i < m_dense.size(); i += m_componentSize) {
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      m_destroy(m_dense.data() + i);
    }
  }

  [[nodiscard]] bool HasComponent(size_t a_entityId) const {
    return a_entityId < m_sparse.size() && m_sparse[a_entityId].has_value();
  }

  /**
   * Attach a component to the specified entity. If the component is already present,
   * overwrite the existing component. The sparse array is used to store the mapping
   * of entity id to dense array index. The dense array stores the components itself.
   * When the sparse array needs resizing, it will be resized by m_sparseIncrement steps.
   * The dense array is resized by m_denseIncrement steps.
   *
   * The sparse array stores std::optional<size_t> where the value is the index in the
   * dense array. If the optional is empty, the entity does not have the component.
   *
   * The dense array stores the components in a contiguous block of memory. The size of
   * each component is determined by m_componentSize. The next free index in the dense
   * array is stored in m_nextIndex.
   *
   * When a component is attached, the sparse array is checked first. If the component
   * is already present, the existing component is overwritten. If not, the component
   * is placed in the next free index in the dense array and the sparse array is updated.
   *
   * @param a_entityId the entity id to attach the component to
   * @param a_component the component to attach
   */
  template <DerivedComponent C>
  void AttachComponent(size_t a_entityId, const C& a_component) {
    // check if sparse array needs resizing
    if (a_entityId >= m_sparse.size()) { m_sparse.resize(a_entityId + m_sparseIncrement, std::nullopt); }

    if (!m_sparse[a_entityId].has_value()) {  // if we don't have a component yet
      // check if dense array needs resizing

      if (m_dense.size() + m_componentSize > m_dense.capacity()) {
        m_dense.reserve(m_dense.capacity() + m_denseIncrement);
      }

      m_dense.resize(m_dense.size() + m_componentSize);
      // place the component in the dense array (placement new approach)
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      new (m_dense.data() + m_dense.size() - m_componentSize) C(a_component);

      m_sparse[a_entityId] = m_nextIndex++;  // save the index in the sparse array
      m_reverse.push_back(a_entityId);       // Add reverse mapping
    } else {                                 // if we already have a component
      // cast into a correct type and overwrite the existing component
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      C& existing = *reinterpret_cast<C*>(m_dense.data() + (*m_sparse[a_entityId] * m_componentSize));
      existing    = C(a_component);
    }
  }

  template <DerivedComponent C>
  void AttachComponent(size_t a_entityId, C&& a_component) {
    // check if sparse array needs resizing
    if (a_entityId >= m_sparse.size()) { m_sparse.resize(a_entityId + m_sparseIncrement, std::nullopt); }

    if (!m_sparse[a_entityId].has_value()) {  // if we don't have a component yet
      // check if dense array needs resizing

      if (m_dense.size() + m_componentSize > m_dense.capacity()) {
        m_dense.reserve(m_dense.capacity() + m_denseIncrement);
      }

      m_dense.resize(m_dense.size() + m_componentSize);
      // place the component in the dense array (placement new approach)
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      new (m_dense.data() + m_dense.size() - m_componentSize) C(std::forward<C>(a_component));

      m_sparse[a_entityId] = m_nextIndex++;  // save the index in the sparse array
      m_reverse.push_back(a_entityId);       // Add reverse mapping
    } else {                                 // if we already have a component
      // cast into a correct type and overwrite the existing component
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      C& existing = *reinterpret_cast<C*>(m_dense.data() + (*m_sparse[a_entityId] * m_componentSize));
      existing    = std::forward<C>(a_component);
    }
  }

  /**
   * Detach a component from the specified entity. If the entity does not have
   * the component, do nothing.
   *
   * This function works by swapping the component to detach with the last
   * component in the dense array and then removing the last component. This
   * is done to prevent holes in the dense array.
   *
   * @param a_entityId the entity id to detach the component from
   */
  template <DerivedComponent C>
  void DetachComponent(size_t a_entityId) {
    if (!HasComponent(a_entityId)) { return; }

    size_t idx     = m_sparse[a_entityId].value();
    size_t idxLast = m_nextIndex - 1;

    // check if we are removing the last component
    if (idx != idxLast) {
      // if not call the destructor on the component we are removing
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      m_destroy(m_dense.data() + (idx * m_componentSize));

      // Move the last component (type C) into idx's slot
      // NOLINTBEGIN (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      new (m_dense.data() + (idx * m_componentSize))
          C(std::move(*reinterpret_cast<C*>(m_dense.data() + (idxLast * m_componentSize))));

      // Destroy the moved-from last component
      m_destroy(m_dense.data() + (idxLast * m_componentSize));
      // NOLINTEND (cppcoreguidelines-pro-bounds-pointer-arithmetic)

      // Update sparse index using reverse mapping
      size_t idLast    = m_reverse[idxLast];
      m_sparse[idLast] = idx;
      m_reverse[idx]   = idLast;
    } else {
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      m_destroy(m_dense.data() + (idx * m_componentSize));
    }

    m_dense.resize(m_dense.size() - m_componentSize);
    m_nextIndex--;
    m_sparse[a_entityId] = std::nullopt;
  }

  template <DerivedComponent C>  // deducing this provides both const & non-const versions
  auto& GetComponent(this auto&& self, size_t a_entityId) {
    // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
    return *reinterpret_cast<C*>(self.m_dense.data() +
                                 (self.m_sparse[a_entityId].value() * self.m_componentSize));
  }

  // Type-erased component removal for entity destruction
  void DetachComponentTypeErased(size_t a_entityId) {
    if (!HasComponent(a_entityId)) { return; }

    size_t idx     = m_sparse[a_entityId].value();
    size_t idxLast = m_nextIndex - 1;

    // check if we are removing the last component
    if (idx != idxLast) {
      // destroy the component we are removing
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      m_destroy(m_dense.data() + (idx * m_componentSize));

      // move-construct last component into idx's slot
      // NOLINTBEGIN (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      m_moveConstruct(m_dense.data() + (idx * m_componentSize),
                      m_dense.data() + (idxLast * m_componentSize));

      // destroy the moved-from last component
      m_destroy(m_dense.data() + (idxLast * m_componentSize));
      // NOLINTEND (cppcoreguidelines-pro-bounds-pointer-arithmetic)

      // update sparse index using reverse mapping
      size_t idLast    = m_reverse[idxLast];
      m_sparse[idLast] = idx;
      m_reverse[idx]   = idLast;
    } else {
      // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-pointer-arithmetic)
      m_destroy(m_dense.data() + (idx * m_componentSize));
    }

    m_dense.resize(m_dense.size() - m_componentSize);
    m_reverse.pop_back();
    m_nextIndex--;
    m_sparse[a_entityId] = std::nullopt;
  }
};
