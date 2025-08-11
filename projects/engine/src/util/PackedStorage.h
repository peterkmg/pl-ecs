#pragma once

#include <cstddef>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

template <typename T>
class PackedStorage {
  std::vector<T>                     m_dense;    // objects
  std::vector<std::optional<size_t>> m_sparse;   // id -> dense index
  std::vector<size_t>                m_reverse;  // dense index -> id
  std::queue<size_t>                 m_freeIds;  // reusable ids
  size_t                             m_nextId{0};

 public:
  PackedStorage()                                    = default;
  PackedStorage(const PackedStorage&)                = delete;
  PackedStorage& operator=(const PackedStorage&)     = delete;
  PackedStorage(PackedStorage&&) noexcept            = default;
  PackedStorage& operator=(PackedStorage&&) noexcept = default;
  ~PackedStorage()                                   = default;

  void Reserve(size_t a_denseCapacity, size_t a_sparseCapacity = 0) {
    m_dense.reserve(a_denseCapacity);
    if (a_sparseCapacity > m_sparse.size()) { m_sparse.resize(a_sparseCapacity, std::nullopt); }
    m_reverse.reserve(a_denseCapacity);
  }

  [[nodiscard]] size_t GetNextId() {
    if (m_freeIds.empty()) { return m_nextId++; }
    auto nextId = m_freeIds.front();
    m_freeIds.pop();
    return nextId;
  }

  template <typename... Args>
  size_t Emplace(Args&&... args) {
    size_t itemId = GetNextId();

    if (itemId >= m_sparse.size()) { m_sparse.resize(itemId + 1, std::nullopt); }

    m_dense.emplace_back(std::forward<Args>(args)...);

    const size_t denseIdx = m_dense.size() - 1;
    m_sparse[itemId]      = denseIdx;
    m_reverse.push_back(itemId);
    return itemId;
  }

  [[nodiscard]] bool Has(size_t a_itemId) const {
    return a_itemId < m_sparse.size() && m_sparse[a_itemId].has_value();
  }

  auto& Get(this auto&& self, size_t a_itemId) {
    return self.m_dense[self.m_sparse[a_itemId].value()];
  }

  void Remove(size_t a_itemId) {
    if (!Has(a_itemId)) { return; }

    const size_t idx     = m_sparse[a_itemId].value();
    const size_t idxLast = m_dense.size() - 1;

    if (idx != idxLast) {
      // move last into idx
      m_dense[idx] = std::move(m_dense[idxLast]);
      // update reverse & sparse for moved element
      const size_t movedId = m_reverse[idxLast];
      m_reverse[idx]       = movedId;
      m_sparse[movedId]    = idx;
    }

    m_dense.pop_back();
    m_reverse.pop_back();
    m_sparse[a_itemId] = std::nullopt;
    m_freeIds.push(a_itemId);
  }

  std::vector<T>&       Dense() { return m_dense; }
  const std::vector<T>& Dense() const { return m_dense; }

  [[nodiscard]] size_t Size() const { return m_dense.size(); }
  [[nodiscard]] bool   Empty() const { return m_dense.empty(); }
};
