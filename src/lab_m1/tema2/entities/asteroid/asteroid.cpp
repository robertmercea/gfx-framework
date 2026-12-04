#include "asteroid.hpp"
#include "glm/common.hpp"
#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/properties/world_object/world_object.hpp"
#include "tema2/utils/colors/colors.hpp"
#include "tema2/utils/random/random.hpp"
#include "tema2/utils/world/world.hpp"

namespace tema2 {
namespace entities {

Asteroid::Asteroid(float radius, const glm::vec3 &origin,
                   const glm::vec3 &velocity)
    : WorldObject(radius, true),
      Renderable("sphere", "VertexColor", utils::colors::ASTEROID_BROWN),
      velocity(velocity) {
  setPosition(origin);
  setScale(glm::vec3(radius, radius, radius));
}

Asteroid::Asteroid()
    : Asteroid(utils::random::randomFloat(MIN_ASTEROID_RADIUS, MAX_ASTEROID_RADIUS),
               utils::random::randomPosition(),
               utils::random::randomVec3(glm::vec3(MIN_ASTEROID_SPEED), glm::vec3(MAX_ASTEROID_SPEED))) {}

void Asteroid::update(float deltaTime) {
  move(deltaTime);
}

void Asteroid::setVelocity(const glm::vec3 &velocity) {
  this->velocity = velocity;
}

glm::vec3 Asteroid::getVelocity() const {
  return this->velocity;
}

void Asteroid::move(float deltaTime) {
  glm::vec3 bounds = utils::world::checkBounds(_position);

  // stop ball from going out of bounds
  if (bounds.x != 0.0f) velocity.x = -std::abs(velocity.x) * bounds.x;
  if (bounds.y != 0.0f) velocity.y = -std::abs(velocity.y) * bounds.y;
  if (bounds.z != 0.0f) velocity.z = -std::abs(velocity.z) * bounds.z;

  // avoid position from going out of bounds
  glm::vec3 clampedPos = glm::clamp(_position,
                                    utils::world::INFERIOR_LIMIT,
                                    utils::world::SUPERIOR_LIMIT);

  // p1 = p0 + v * dt
  setPosition(clampedPos + velocity * deltaTime);
}

void Asteroid::render(const RenderFunction &renderFunc,
                      const RenderContext &ctx) const {
  renderFunc(_meshName, _shaderName, ctx.parentMatrix * getModelMatrix());
}

} // namespace entities
} // namespace tema2
