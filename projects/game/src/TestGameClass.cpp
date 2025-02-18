#include "TestGameClass.h"

// #include <doctest/doctest.h>
i32_t TestGameClass::add(i32_t left, i32_t right) { return left + right; }

#pragma region TestGameClassTest
TEST_CASE("TestGameClass") { CHECK(TestGameClass::add(1, 2) == 3); }
#pragma endregion
