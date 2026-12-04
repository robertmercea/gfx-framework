#include "asteroid.hpp"
#include "glm/common.hpp"
#include "glm/geometric.hpp"
#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/properties/world_object/world_object.hpp"
#include "tema2/utils/colors/colors.hpp"
#include "tema2/utils/random/random.hpp"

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
  // speed := magnitude of velocity
  auto speed = glm::length(velocity);
  // https://www.wikihow.com/Find-Direction-of-a-Vector
  auto direction = glm::sign(glm::atan(velocity.y / velocity.x));
  // final delta p
  auto displacement = velocity * speed * direction * deltaTime;

  // p1 = p0 + delta p
  setPosition(_position + displacement);
}

void Asteroid::render(const RenderFunction &renderFunc,
                      const RenderContext &ctx) const {
  renderFunc(_meshName, _shaderName, ctx.parentMatrix * getModelMatrix());
}

} // namespace entities
} // namespace tema2
