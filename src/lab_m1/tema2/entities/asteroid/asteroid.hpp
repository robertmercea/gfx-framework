#pragma once

#include "glm/ext/vector_float3.hpp"
#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/properties/world_object/world_object.hpp"

namespace tema2 {
namespace entities {

using namespace properties;

class Asteroid : public WorldObject, private Renderable {
public:
  // constructor with random data
  Asteroid();
  // constructor with set data
  Asteroid(float radius, const glm::vec3 &origin, const glm::vec3 &velocity);

  glm::vec3 getVelocity() const;
  void setVelocity(const glm::vec3 &velocity);
  void update(float deltaTime);
  void render(const RenderFunction &renderFunc, const RenderContext &ctx) const;

private:
  static constexpr float MIN_ASTEROID_RADIUS = 0.25f;
  static constexpr float MAX_ASTEROID_RADIUS = 1.50f;
  static constexpr float MIN_ASTEROID_SPEED = 0.05f;
  static constexpr float MAX_ASTEROID_SPEED = 5.00f;

  glm::vec3 velocity;

  void move(float deltaTime);
  void checkWorldLimits();

};

} // namespace entities
} // namespace tema2
