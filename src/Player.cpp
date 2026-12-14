#include "Player.h"
#include <raylib.h>
// simple getters
Vec2 Player::getPosition() const { return position; }
Vec2 Player::getSize() const { return size; }

// helper functions for update
//  gets direction value for easy math computation
float Player::getDirection(const Input &input) const {
  float dirValue = 0;
  if (input.right) {
    dirValue += 1;
  }
  if (input.left) {
    dirValue -= 1;
  }
  return dirValue;
}
// TODO expand this
void Player::groundMovement(float dir, float dt) {
  velocity.x = dir * characterStats.initialDashSpeed;
}
// draw the player square
void Player::draw() const {
  DrawRectangleV(Vector2{position.x, position.y}, Vector2{size.x, size.y},
                 colorSquare);
}
// execute logic to apply to fighters when landing
void Player::land(float platformTop) {
  position.y = platformTop - size.y;
  velocity.y = 0;
  doubleJumpsRemaining = characterStats.doubleJumpAmount;
  grounded = true;
}
//TODO expand this
void Player::update(const Input &input, float dt) {
  float dir = getDirection(input);
  if (dir != 0) {
    if (dir < 0) {
      facing = FacingDirection::LEFT;
    } else {
      facing = FacingDirection::RIGHT;
    }
  }
    groundMovement(dir, dt);
    position += velocity * dt;
}
