#include "Player.h"
#include <raylib.h>
int main() {
  // init app
  InitWindow(1000, 1000, "FIGHT!");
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
    input1.downPressed = IsKeyPressed(KEY_S);
    player1.update(input1, GetFrameTime());
    // TEMP floor until the stage exists
    const float floorY = 800;
    if (player1.getPosition().y + player1.getSize().y >= floorY) {
      player1.land(floorY);
    }
    BeginDrawing();
    ClearBackground(SKYBLUE);
    DrawLine(0, floorY, 1000, floorY, DARKGRAY); // TEMP floor
    player1.draw();

    EndDrawing();
  }
  // close app
  CloseWindow();
}
