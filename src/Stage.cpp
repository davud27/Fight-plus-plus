#include "Stage.hpp"
#include <raylib.h>
Stage::Stage() {
    // x, y (top), width, height, soft -- centered in the 1800 px window
    plats.push_back(Platform {350, 750, 1100, 30, false}); // main stage
    plats.push_back(Platform {510, 630, 200, 12, true});  // left
    plats.push_back(Platform {1090, 630, 200, 12, true});  // right
    plats.push_back(Platform {800, 510, 200, 12, true});  // top
}
void Stage::draw() const {
  for (const Platform &plat : plats) {
    DrawRectangle(plat.x, plat.y, plat.width, plat.height, BLACK);
  }
}
const std::vector<Platform>& Stage::getPlatforms() const{
    return plats;
}
