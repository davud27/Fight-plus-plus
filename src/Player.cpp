#include "Player.hpp"
#include <algorithm>
#include <iostream>
#include <raylib.h>
//destructor
Player::~Player(){
  std::cout << "player destroyed" <<std::endl;
}
// simple getters
Vec2 Player::getPosition() const { return position; }
Vec2 Player::getSize() const { return size; }
Vec2 Player::getVelocity() const {return velocity;}
bool Player::isDropping() const { return dropTimer > 0; }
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

void Player::handleJump(const Input &input) {
  if (!input.jump) {
    return;
  }
  if (grounded) {

    fastFalling = false;
    velocity.y = -characterStats.jumpForce;
  } else {
    if (doubleJumpsRemaining > 0) {

      fastFalling = false;
      velocity.y = -characterStats.jumpForce;
      doubleJumpsRemaining -= 1;
      // double jump while holding a direction snaps to max air speed that way
      float dir = getDirection(input);
      if (dir != 0) {
        velocity.x = dir * characterStats.maxAirSpeed;
      }
    }
  }
}
// TODO expand this
void Player::groundMovement(float dir, float dt) {
  // standing still
  doubleJumpsRemaining = characterStats.doubleJumpAmount;
  if (dir == 0) {
    dashTimer = 0;
    if (velocity.x > 0) {
      velocity.x = std::max(velocity.x - (characterStats.traction * dt), 0.0f);
    } else if (velocity.x < 0) {
      velocity.x = std::min(velocity.x + (characterStats.traction * dt), 0.0f);
    }
    // start a new dash
  } else if ((dir * velocity.x) <= 0) {
    velocity.x = (dir * characterStats.initialDashSpeed);
    dashTimer = DASH_DURATION;
  } else if (dashTimer > 0) {
    dashTimer -= dt;
  } else {
    velocity.x = dir * characterStats.maxDashSpeed;
  }
}
void Player::airMovement(float dir, float dt) {
  if (dir != 0 && (dir * velocity.x) < characterStats.maxAirSpeed) {
    velocity.x += (dir * characterStats.airAcceleration * dt);
    if ((dir * velocity.x) > characterStats.maxAirSpeed) {
      velocity.x = (dir * characterStats.maxAirSpeed);
    }
  }
  if (velocity.x > characterStats.maxAirSpeed) {
    velocity.x = std::max((velocity.x - characterStats.airResistance * dt),
                          characterStats.maxAirSpeed);
  } else if (velocity.x < -characterStats.maxAirSpeed) {
    velocity.x = std::min((velocity.x + characterStats.airResistance * dt),
                          -characterStats.maxAirSpeed);
  }
}
void Player::handleFastFall(const Input &input) {
  if (!grounded && velocity.y > -FAST_FALL_WINDOW && input.downPressed) {
    fastFalling = true;
    velocity.y = characterStats.fastFallSpeed;
  }
}
// double tap down while standing on a soft platform to drop through it
void Player::handleDropThrough(const Input &input) {
  if (!input.downPressed) {
    return;
  }
  if (grounded && onSoftPlatform && downTapTimer > 0) {
    dropTimer = DROP_DURATION;
    downTapTimer = 0;
  } else {
    downTapTimer = DOUBLE_TAP_WINDOW;
  }
}
void Player::applyGravity(float dt) {
  if (!grounded) {
    if (fastFalling) {
      velocity.y = std::min((velocity.y + (dt * characterStats.gravity)),
                            characterStats.fastFallSpeed);
    } else {
      velocity.y = std::min((velocity.y + (dt * characterStats.gravity)),
                            characterStats.maxFallSpeed);
    }
  }
}

// draw the player square
void Player::draw() const {
  DrawRectangleV(Vector2{position.x, position.y}, Vector2{size.x, size.y},
                 colorSquare);
}
// execute logic to apply to fighters when landing
void Player::land(float platformTop, bool soft) {
  onSoftPlatform = soft;
  dropTimer = 0;
  position.y = platformTop - size.y;
  velocity.y = 0;
  doubleJumpsRemaining = characterStats.doubleJumpAmount;
  grounded = true;
  fastFalling = false;
}
// TODO expand this
void Player::update(const Input &input, float dt) {
  float dir = getDirection(input);
  if (dir != 0) {
    if (dir < 0) {
      facing = FacingDirection::LEFT;
    } else {
      facing = FacingDirection::RIGHT;
    }
  }
  if (grounded) {

    groundMovement(dir, dt);
  } else {
    airMovement(dir, dt);
  }
  downTapTimer -= dt;
  dropTimer -= dt;
  handleJump(input);

  handleFastFall(input);
  handleDropThrough(input); // after fast fall so the drop frame can't fast fall
  grounded = false;
  applyGravity(dt);
  position += velocity * dt;
}
