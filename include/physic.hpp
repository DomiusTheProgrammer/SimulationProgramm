#pragma once

#include "math.hpp"

class Physic {
public:
  void Update(float deltaTime);
  void ApplyForce(float force, Vec2 direction);

  // Setters for various physical properties
  Vec2 SetGravity(float value1, float value2);
  void SetFriction(float value1);
  void SetDrag(float value);
  void SetPosition(Vec2 position);
  void SetVelocity(Vec2 velocity);

  // Getters for various physical properties
  Vec2 GetGravity() const;
  float GetFriction() const;
  float GetDrag() const;
  Vec2 GetPosition() const;
  Vec2 GetVelocity() const;

  void Reset();

private:
  Vec2 position_{400.0f, 300.0f};
  Vec2 velocity_{};
  Vec2 force_{};
  Vec2 gravity_{0.0f, 9.81f};

  float mass_ = 1.0f;
  float friction_ = 0.0f;
  float drag_ = 0.0f;
};