#include "Player.hpp"
#include <raylib.h>
#include "Stage.hpp"
int main() {
  // init app
  InitWindow(1800, 1000, "FIGHT!");
  SetTargetFPS(60);
  // set square varibles
  BaseStats baseStats;
  Player player1(Vec2{880, 450}, RED, baseStats);
  Stage stage;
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
    float dt = GetFrameTime();
    player1.update(input1, dt);
    // land on platforms (moves to GameState later)
    Vec2 pos = player1.getPosition();
    Vec2 size = player1.getSize();
    Vec2 vel = player1.getVelocity();
    float bottom = pos.y + size.y;
    float prevBottom = bottom - vel.y * dt; // feet before this frame's move
    for (const Platform &plat : stage.getPlatforms()) {
      bool overlapX = pos.x + size.x > plat.x && pos.x < plat.x + plat.width;
      bool falling = vel.y >= 0;
      // feet were above the top last frame and are at/below it now, so fast
      // falls can't skip through thin platforms
      bool crossedTop = prevBottom <= plat.y && bottom >= plat.y;
      if (plat.soft && player1.isDropping()) {
        continue; // dropping through soft platforms
      }
      if (overlapX && falling && crossedTop) {
        player1.land(plat.y, plat.soft);
        break;
      }
    }
    BeginDrawing();
    ClearBackground(SKYBLUE);
    stage.draw();
    player1.draw();

    EndDrawing();
  }
  // close app
  CloseWindow();
}
