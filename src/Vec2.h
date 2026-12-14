#pragma once
#include <iostream>

//2d vector for position, velocity and size
struct Vec2 {
  float x, y;

  //constructors
  Vec2() : x(0), y(0) {}
  Vec2(float num1, float num2) : x(num1), y(num2) {}

  //member op overloads, change this vector
  Vec2 &operator+=(const Vec2 &rhs) {
    x += rhs.x;
    y += rhs.y;
    return *this;
  }
  Vec2 &operator-=(const Vec2 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    return *this;
  }
  Vec2 &operator*=(float rhs) {
    x *= rhs;
    y *= rhs;
    return *this;
  }
};
//non-member op overloads, return a new vector
inline Vec2 operator+(const Vec2 &lhs, const Vec2 &rhs) {
  return {lhs.x + rhs.x, lhs.y + rhs.y};
}
inline Vec2 operator-(const Vec2 &lhs, const Vec2 &rhs) {
  return {lhs.x - rhs.x, lhs.y - rhs.y};
}
inline Vec2 operator*(const Vec2 &lhs, const float rhs) {
  return {lhs.x * rhs, lhs.y * rhs};
}
//print a vector with cout
inline std::ostream &operator<<(std::ostream &out, const Vec2 &vec) {
  out << "x: " << vec.x << " y: " << vec.y;
  return out;
}
