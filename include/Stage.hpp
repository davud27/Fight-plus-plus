#pragma once
#include <vector>
struct Platform {
    float x,y,width,height;
    bool soft;
};
class Stage{
    private:
    std::vector<Platform> plats;
    public:
    Stage();
    void draw() const;
    const std::vector<Platform>& getPlatforms() const;
};
