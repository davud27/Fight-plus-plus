#pragma once
// base platform, subclasses decide how they look and who can land
class Platform {
protected:
  float x, y, width, height;

public:
  Platform(float x, float y, float width, float height);
  virtual ~Platform() = default; // deleted through a base pointer
  float getX() const;
  float getY() const;
  float getWidth() const;
  float getHeight() const;
  // default: anyone can land, subclasses can override
  virtual bool canLand(bool dropping) const;
  // pure virtual: every subclass must write its own
  virtual bool isSoft() const = 0;
  virtual void draw() const = 0;
};

// solid ground, can't drop through
class HardPlatform : public Platform {
public:
  HardPlatform(float x, float y, float width, float height);
  bool isSoft() const override;
  void draw() const override;
};

// pass-through platform, ignored while dropping
class SoftPlatform : public Platform {
public:
  SoftPlatform(float x, float y, float width, float height);
  bool canLand(bool dropping) const override;
  bool isSoft() const override;
  void draw() const override;
};
