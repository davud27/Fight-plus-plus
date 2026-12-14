#include "Player.h"
#include <raylib.h>
int main() {
  // init app
  InitWindow(900, 900, "FIGHT!");
  SetTargetFPS(60);
  // set square varibles
  BaseStats baseStats;
  Player player1(Vec2{450, 450}, RED, baseStats);
  // run app
  while (!WindowShouldClose()) {
    // set up window

    Input input1;
    input1.right = IsKeyDown(KEY_D);
    input1.left = IsKeyDown(KEY_A);
    input1.down = IsKeyDown(KEY_S);
    input1.up = IsKeyDown(KEY_W);
    input1.jump = IsKeyPressed(KEY_SPACE);
    player1.update(input1, GetFrameTime());
    BeginDrawing();
    ClearBackground(SKYBLUE);
    player1.draw();

    EndDrawing();
  }
  // close app
  CloseWindow();
}
