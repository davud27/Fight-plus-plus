#pragma once
#include "Vec2.hpp"
#include <raylib.h>

enum class FacingDirection { RIGHT, LEFT };

// one frame of input for a player, filled in by main
struct Input {
  bool left, right, up, down, jump;
  bool downPressed; // only true on the frame down is first pressed
  bool attack, special; // only true on the frame they're pressed

  Input()
      : left(false), right(false), up(false), down(false), jump(false),
        downPressed(false), attack(false), special(false) {}
};
// character tuning numbers
struct BaseStats {
  // speeds in pixels/second, accelerations in pixels/second^2
  float walkSpeed, jumpForce, gravity, maxFallSpeed, initialDashSpeed,
      maxDashSpeed, airAcceleration, maxAirSpeed, traction, airResistance,
      fastFallSpeed;
  int doubleJumpAmount;
  BaseStats()
      : walkSpeed(347), jumpForce(800), gravity(2400), maxFallSpeed(517),
        initialDashSpeed(560), maxDashSpeed(442), airAcceleration(1400),
        maxAirSpeed(400), traction(2850), airResistance(400),
        fastFallSpeed(827), doubleJumpAmount(1) {}
};

class Player {
private:
  BaseStats characterStats;
  Vec2 position, velocity, size; // position is the top left corner
  Color colorSquare;
  bool grounded;
  int doubleJumpsRemaining;
  FacingDirection facing;
  float dashTimer; // seconds left in the initial dash; 0 = not dashing
  bool fastFalling;
  bool onSoftPlatform; // what we last landed on, set by land()
  float downTapTimer;  // time left to double tap down
  float dropTimer;     // time left ignoring soft platforms
  // update helpers
  float getDirection(const Input &input) const;
  void groundMovement(float dir, float dt);
  void airMovement(float dir, float dt);
  void handleJump(const Input &input);
  void handleFastFall(const Input &input);
  void handleDropThrough(const Input &input);
  void applyGravity(float dt);

public:
  // same for every character, so a shared constant instead of a stat
  static constexpr float DASH_DURATION = 10.0f / 60.0f; // 10 frames
  // can fast fall while still rising slower than this (px/s), i.e. just before the peak
  static constexpr float FAST_FALL_WINDOW = 300.0f;
  // double tap down within this many seconds to drop through a soft platform
  static constexpr float DOUBLE_TAP_WINDOW = 0.25f;
  // how long soft platforms are ignored after dropping
  static constexpr float DROP_DURATION = 0.2f;

  Player(Vec2 startPosition, Color color, BaseStats stats)
      : characterStats(stats), position(startPosition), velocity(0, 0),
        size(40, 40), colorSquare(color), grounded(false),
        doubleJumpsRemaining(stats.doubleJumpAmount),
        facing(FacingDirection::RIGHT), dashTimer(0), fastFalling(false),
        onSoftPlatform(false), downTapTimer(0), dropTimer(0) {}
  ~Player();
  void update(const Input &input, float dt);
  void draw() const;
  // simple getters
  Vec2 getPosition() const;
  Vec2 getSize() const;
  Vec2 getVelocity() const;
  bool isDropping() const; // true while falling through soft platforms
  // called by gamestate when landing on a platform
  void land(float platformTop, bool soft = false);
};
