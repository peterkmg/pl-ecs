#include "TestClass.h"

i32_t TestClass::add(i32_t left, i32_t right) const {
  return left + right;
}

#ifdef BUILD_UNIT_TESTS
TEST_CASE("TestClass") {
  TestClass testClass;
  CHECK(testClass.add(1, 2) == 3);
}

#endif  // BUILD_UNIT_TESTS
