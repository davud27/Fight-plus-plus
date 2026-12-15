#include "Controls.hpp"
#include "Player.hpp"
#include "Stage.hpp"
#include <memory>
#include <raylib.h>
#include <vector>
int main() {
  // init app
  InitWindow(1800, 1000, "FIGHT!");
  SetTargetFPS(60);

  // players, owned by unique_ptrs
  BaseStats baseStats;
  std::vector<std::unique_ptr<Player>> players;
  players.push_back(std::make_unique<Player>(Vec2{500, 450}, RED, baseStats));
  players.push_back(std::make_unique<Player>(Vec2{1080, 450}, BLUE, baseStats));

  // key bindings, attack / special on the other hand
  KeyBindings p1KeyBinds = {{Action::Left, KEY_A},     {Action::Right, KEY_D},
                            {Action::Up, KEY_W},       {Action::Down, KEY_S},
                            {Action::Jump, KEY_SPACE}, {Action::Attack, KEY_J},
                            {Action::Special, KEY_K}};
  KeyBindings p2KeyBinds = {
      {Action::Left, KEY_LEFT},      {Action::Right, KEY_RIGHT},
      {Action::Up, KEY_UP},          {Action::Down, KEY_DOWN},
      {Action::Jump, KEY_RIGHT_ALT}, {Action::Attack, KEY_COMMA},
      {Action::Special, KEY_PERIOD}};
  // same order as players, so keyBindings[i] belongs to players[i]
  std::vector<KeyBindings> keyBindings;
  keyBindings.push_back(p1KeyBinds);
  keyBindings.push_back(p2KeyBinds);

  Stage stage;

  // run app
  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    // update each player
    for (size_t i = 0; i < players.size(); i++) {
      Player &player = *players[i];
      Input input = readInput(keyBindings[i]);
      player.update(input, dt);

      // land on platforms (moves to GameState later)
      Vec2 pos = player.getPosition();
      Vec2 size = player.getSize();
      Vec2 vel = player.getVelocity();
      float bottom = pos.y + size.y;
      float prevBottom = bottom - vel.y * dt; // feet before this frame's move
      for (const Platform &plat : stage.getPlatforms()) {
        bool overlapX = pos.x + size.x > plat.x && pos.x < plat.x + plat.width;
        bool falling = vel.y >= 0;
        // feet were above the top last frame and are at/below it now, so fast
        // falls can't skip through thin platforms
        bool crossedTop = prevBottom <= plat.y && bottom >= plat.y;
        if (plat.soft && player.isDropping()) {
          continue; // dropping through soft platforms
        }
        if (overlapX && falling && crossedTop) {
          player.land(plat.y, plat.soft);
          break;
        }
      }
    }

    // draw
    BeginDrawing();
    ClearBackground(SKYBLUE);
    stage.draw();
    for (const auto &player : players) {
      player->draw();
    }
    EndDrawing();
  }
  // close app
  CloseWindow();
}
