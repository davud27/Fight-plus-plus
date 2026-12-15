#include "Controls.hpp"

// look up each action's key in this player's bindings
Input readInput(const KeyBindings &keyBindings) {
  Input input;
  input.right = IsKeyDown(keyBindings.at(Action::Right));
  input.left = IsKeyDown(keyBindings.at(Action::Left));
  input.down = IsKeyDown(keyBindings.at(Action::Down));
  input.up = IsKeyDown(keyBindings.at(Action::Up));
  input.jump = IsKeyPressed(keyBindings.at(Action::Jump));
  input.downPressed = IsKeyPressed(keyBindings.at(Action::Down));
  input.attack = IsKeyPressed(keyBindings.at(Action::Attack));
  input.special = IsKeyPressed(keyBindings.at(Action::Special));
  return input;
}
