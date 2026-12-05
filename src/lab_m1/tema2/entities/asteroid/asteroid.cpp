#include "asteroid.hpp"
#include "glm/common.hpp"
#include "glm/geometric.hpp"
#include "tema2/properties/movable_object/movable_object.hpp"
#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/properties/world_object/world_object.hpp"
#include "tema2/utils/colors/colors.hpp"
#include "tema2/utils/random/random.hpp"
#include "tema2/utils/world/world.hpp"

namespace tema2 {
namespace entities {

unsigned int Asteroid::asteroidCount = 0;

Asteroid::Asteroid(float radius, const glm::vec3 &origin,
                   const glm::vec3 &velocity)
    : MovableObject(velocity, radius, true, "asteroid" + std::to_string(asteroidCount++)),
      Renderable("sphere", "VertexColor", utils::colors::ASTEROID_BROWN) {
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

void Asteroid::move(float deltaTime) {
  glm::vec3 bounds = utils::world::checkBounds(_position);

  // stop ball from going out of bounds
  if (bounds.x != 0.0f) _velocity.x = -std::abs(_velocity.x) * bounds.x;
  if (bounds.y != 0.0f) _velocity.y = -std::abs(_velocity.y) * bounds.y;
  if (bounds.z != 0.0f) _velocity.z = -std::abs(_velocity.z) * bounds.z;

  // avoid position from going out of bounds
  glm::vec3 clampedPos = glm::clamp(_position,
                                    utils::world::INFERIOR_LIMIT,
                                    utils::world::SUPERIOR_LIMIT);

  // p1 = p0 + v * dt
  setPosition(clampedPos + _velocity * deltaTime);
}

void Asteroid::render(const RenderFunction &renderFunc,
                      const RenderContext &ctx) const {
  renderFunc(_meshName, _shaderName, ctx.parentMatrix * getModelMatrix());
}

void Asteroid::handleCollision(const WorldObject &other) {
  // get the other's component that caused the collision
  const auto collisionComponent = getCollisionObject(&other);
  if (!collisionComponent) return;

  // C1 - C2
  glm::vec3 collisionVector = collisionComponent->getPosition() - this->getPosition();
  // versor of C1 - C2
  glm::vec3 collisionDirection = glm::normalize(collisionVector);

  // r1 /\ r2 = r1 + r2 - ||C1 - C2||
  float intersectionLength = this->getBoundingRadius() +
                             collisionComponent->getBoundingRadius() -
                             glm::length(collisionVector);

  // because fuck floating point math
  float marginOfError = std::max(intersectionLength * 0.05f, 0.1f);

  // move self away in the opposite direction of the collision
  // setPosition(getPosition() - collisionDirection * (intersectionLength + marginOfError));

  // fancily ricochet away from the object
  setVelocity(glm::length(getVelocity()) * -collisionDirection);
}


} // namespace entities
} // namespace tema2
