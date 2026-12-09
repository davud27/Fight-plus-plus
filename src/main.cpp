#include <raylib.h>

int main() {
  // init app
  InitWindow(600, 600, "FIGHT!");
  SetTargetFPS(60);

  // run app
  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(SKYBLUE);
    DrawRectangle(300, 300, 100, 100, RED);

    EndDrawing();
  }
  // close app
  CloseWindow();
}
