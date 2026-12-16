#include "Platform.hpp"
#include <raylib.h>

// base
Platform::Platform(float x, float y, float width, float height)
    : x(x), y(y), width(width), height(height) {}
float Platform::getX() const { return x; }
float Platform::getY() const { return y; }
float Platform::getWidth() const { return width; }
float Platform::getHeight() const { return height; }
bool Platform::canLand(bool) const { return true; }

// hard: keeps the default canLand
HardPlatform::HardPlatform(float x, float y, float width, float height)
    : Platform(x, y, width, height) {}
bool HardPlatform::isSoft() const { return false; }
void HardPlatform::draw() const {
  DrawRectangleRec(Rectangle{x, y, width, height}, BLACK);
}

// soft: can't land while dropping through
SoftPlatform::SoftPlatform(float x, float y, float width, float height)
    : Platform(x, y, width, height) {}
bool SoftPlatform::canLand(bool dropping) const { return !dropping; }
bool SoftPlatform::isSoft() const { return true; }
void SoftPlatform::draw() const {
  DrawRectangleRec(Rectangle{x, y, width, height}, DARKGRAY);
}
