#include "Stage.hpp"
Stage::Stage() {
  // x, y (top), width, height -- centered in the 1800 px window
  plats.push_back(std::make_unique<HardPlatform>(350, 750, 1100, 30)); // main
  plats.push_back(std::make_unique<SoftPlatform>(510, 630, 200, 12));  // left
  plats.push_back(std::make_unique<SoftPlatform>(1090, 630, 200, 12)); // right
  plats.push_back(std::make_unique<SoftPlatform>(800, 510, 200, 12));  // top
}
// each platform draws itself, virtual picks hard or soft
void Stage::draw() const {
  for (const auto &plat : plats) {
    plat->draw();
  }
}
const std::vector<std::unique_ptr<Platform>> &Stage::getPlatforms() const {
  return plats;
}
