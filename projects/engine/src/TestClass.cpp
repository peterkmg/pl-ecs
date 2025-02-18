#include "TestClass.h"

void TestClass::test() const {
  raylib::Window window(800, 600, "Hello World");
  window.SetTargetFPS(60);
  while (!window.ShouldClose()) {
    window.BeginDrawing();
    window.ClearBackground(raylib::Color::RayWhite());
    raylib::DrawText("Hello, World!", 10, 10, 20, raylib::Color::DarkGray());
    window.EndDrawing();
  }
  window.Close();
}

i32_t TestClass::add(i32_t left, i32_t right) const { return left + right; }

#pragma region TestClassTest
TEST_CASE("TestClass") {
  TestClass testClass;
  CHECK(testClass.add(1, 2) == 3);
}

#pragma endregion
