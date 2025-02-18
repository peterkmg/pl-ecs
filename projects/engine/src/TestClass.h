#pragma once

class TestClass {
 public:
  auto               test() const -> void;
  [[nodiscard]] auto add(i32_t left, i32_t right) const -> i32_t;
};
