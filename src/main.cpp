#include <raylib.h>

int main() {
  // init app
  InitWindow(600, 600, "FIGHT!");
  SetTargetFPS(60);
  // set square varibles
  int playerX = 300;
  int playerY = 300;
  // run app
  while (!WindowShouldClose()) {
    // set up window
    // control square
    if (IsKeyDown(KEY_D)) {
      playerX += 5;
    }

    if (IsKeyDown(KEY_A)) {
      playerX -= 5;
    }
    BeginDrawing();
    ClearBackground(SKYBLUE);

    DrawRectangle(playerX, playerY, 100, 100, RED);

    EndDrawing();
  }
  // close app
  CloseWindow();
}
