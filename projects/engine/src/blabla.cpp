#include "blabla.h"

#include <raylib.h>

void TestClass::test() {
	i32_t arr[] = {1, 2, 3, 4, 5};
	InitWindow(800, 600, "Hello World");
	SetTargetFPS(60);
	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(RAYWHITE);
		DrawText("Hello, World!", 10, 10, 20, DARKGRAY);
		EndDrawing();
	}
	CloseWindow();
}
