
class Entity {
  size_t m_id;

 public:
  explicit Entity(size_t a_id) : m_id(a_id) {}
  [[nodiscard]] size_t ID() const { return m_id; }
};
