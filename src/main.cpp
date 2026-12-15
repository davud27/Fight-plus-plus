#include "Player.hpp"
#include <raylib.h>
#include "Stage.hpp"
#include "Controls.hpp"
int main() {
  // init app
  InitWindow(1800, 1000, "FIGHT!");
  SetTargetFPS(60);
  // set square varibles
  BaseStats baseStats;
  Player player1(Vec2{880, 450}, RED, baseStats);
  Stage stage;
  // key bindings: attack / special on the other hand
  KeyBindings p1KeyBinds = {
      {Action::Left, KEY_A},    {Action::Right, KEY_D},
      {Action::Up, KEY_W},      {Action::Down, KEY_S},
      {Action::Jump, KEY_SPACE},    {Action::Attack, KEY_J},
      {Action::Special, KEY_K}};
  KeyBindings p2KeyBinds = {
      {Action::Left, KEY_LEFT}, {Action::Right, KEY_RIGHT},
      {Action::Up, KEY_UP},     {Action::Down, KEY_DOWN},
      {Action::Jump, KEY_RIGHT_ALT},   {Action::Attack, KEY_COMMA},
      {Action::Special, KEY_PERIOD}};
  // run app
  while (!WindowShouldClose()) {
    Input input1 = readInput(p1KeyBinds);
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
