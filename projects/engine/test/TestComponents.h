#pragma once

#include <cstdint>

#include "Component.h"

// Test-specific components for engine testing
// These components are self-contained and don't depend on game code

struct CPosition2D : public Component {
  float x{0.0F};
  float y{0.0F};

  CPosition2D() = default;
  CPosition2D(float a_x, float a_y) : x(a_x), y(a_y) {}
};

struct CVelocity2D : public Component {
  float x{0.0F};
  float y{0.0F};

  CVelocity2D() = default;
  CVelocity2D(float a_x, float a_y) : x(a_x), y(a_y) {}
};

struct CTexture2D : public Component {
  uint32_t textureId{0};
  float    width{0.0F};
  float    height{0.0F};

  CTexture2D() = default;
  CTexture2D(uint32_t id, float w, float h) : textureId(id), width(w), height(h) {}
};

struct CColor : public Component {
  uint8_t r{255};
  uint8_t g{255};
  uint8_t b{255};
  uint8_t a{255};

  CColor() = default;
  CColor(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255)
      : r(red), g(green), b(blue), a(alpha) {}
};
