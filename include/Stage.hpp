#pragma once
#include "Platform.hpp"
#include <memory>
#include <vector>
class Stage {
private:
  // pointers to the base so hard and soft platforms share one vector
  std::vector<std::unique_ptr<Platform>> plats;

public:
  Stage();
  void draw() const;
  const std::vector<std::unique_ptr<Platform>> &getPlatforms() const;
};
