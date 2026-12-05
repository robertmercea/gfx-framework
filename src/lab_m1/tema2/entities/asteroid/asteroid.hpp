#pragma once

#include "glm/ext/vector_float3.hpp"
#include "tema2/properties/movable_object/movable_object.hpp"
#include "tema2/properties/renderable/renderable.hpp"

namespace tema2 {
namespace entities {

using namespace properties;

class Asteroid : public MovableObject, private Renderable {
public:
  // constructor with random data
  Asteroid();
  // constructor with set data
  Asteroid(float radius, const glm::vec3 &origin, const glm::vec3 &velocity);

  void update(float deltaTime);
  void render(const RenderFunction &renderFunc, const RenderContext &ctx) const override;
  void handleCollision(const WorldObject &other) override;

private:
  static constexpr float MIN_ASTEROID_RADIUS = 0.25f;
  static constexpr float MAX_ASTEROID_RADIUS = 1.50f;
  static constexpr float MIN_ASTEROID_SPEED = 0.05f;
  static constexpr float MAX_ASTEROID_SPEED = 5.00f;
  static unsigned int asteroidCount;

  void move(float deltaTime);
  void checkWorldLimits();

};

} // namespace entities
} // namespace tema2
