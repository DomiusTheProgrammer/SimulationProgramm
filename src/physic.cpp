#include "physic.hpp"
#include "math.hpp"

void Physic::Update(float deltaTime) {
  // Update physics simulation here
}

void Physic::ApplyForce(float force, Vec2 direction) {
  // Apply force to the physics simulation here
}

Vec2 Physic::SetGravity(float value1, float value2) {
  gravity_ = Vec2{value1, value2};
  return gravity_;
}

void Physic::SetFriction(float value) { friction_ = value; }

void Physic::SetDrag(float value) { drag_ = value; }

void Physic::SetPosition(Vec2 position) { position_ = position; }

void Physic::SetVelocity(Vec2 velocity) { velocity_ = velocity; }

Vec2 Physic::GetPosition() const { return position_; }

Vec2 Physic::GetVelocity() const { return velocity_; }

Vec2 Physic::GetGravity() const { return gravity_; }

float Physic::GetFriction() const { return friction_; }

float Physic::GetDrag() const { return drag_; }

void Physic::Reset() {
  position_ = Vec2{400.0f, 300.0f};
  velocity_ = Vec2{0.0f, 0.0f};
  force_ = Vec2{0.0f, 0.0f};
  gravity_ = Vec2{0.0f, 9.81f};
  mass_ = 1.0f;
  friction_ = 0.0f;
  drag_ = 0.0f;
}
