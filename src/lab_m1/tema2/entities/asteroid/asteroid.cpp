#include "asteroid.hpp"
#include "glm/geometric.hpp"
#include "tema2/properties/movable_object/movable_object.hpp"
#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/properties/world_object/world_object.hpp"
#include "tema2/utils/colors/colors.hpp"
#include "tema2/utils/random/random.hpp"

namespace tema2 {
namespace entities {

unsigned int Asteroid::asteroidCount = 0;

Asteroid::Asteroid(float radius, const glm::vec3 &origin,
                   const glm::vec3 &velocity)
    : MovableObject(velocity, radius, true, "asteroid" + std::to_string(asteroidCount++)),
      Renderable("sphere", "AsteroidShape" + std::to_string(1 + asteroidCount % 3), utils::colors::ASTEROID_BROWN) {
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
