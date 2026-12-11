#pragma once

struct Vec2 {
  float x = 0.0f;
  float y = 0.0f;
};

inline Vec2 operator+(Vec2 a, Vec2 b) { return Vec2{a.x + b.x, a.y + b.y}; }
inline Vec2 operator-(Vec2 a, Vec2 b) { return Vec2{a.x - b.x, a.y - b.y}; }
inline Vec2 operator*(Vec2 value, float scalar) {
  return Vec2{value.x * scalar, value.y * scalar};
}
inline Vec2 operator/(Vec2 value, float scalar) {
  return Vec2{value.x / scalar, value.y / scalar};
}