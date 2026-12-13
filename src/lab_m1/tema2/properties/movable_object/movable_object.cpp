#include "movable_object.hpp"
#include "glm/gtx/quaternion.hpp"
#include "tema2/properties/world_object/world_object.hpp"
#include "tema2/utils/world/world.hpp"

namespace tema2 {
namespace properties {

MovableObject::MovableObject(const glm::vec3 &velocity, float hitboxRadius,
                 bool collisionsEnabled, const std::string &name)
    : WorldObject(hitboxRadius, collisionsEnabled, name), _velocity(velocity) {}

void MovableObject::move(float deltaTime) {
  glm::vec3 bounds = utils::world::checkBounds(_position);

  // stop object from going out of bounds
  if (bounds.x != 0.0f)
    _velocity.x = -std::abs(_velocity.x) * bounds.x;
  if (bounds.y != 0.0f)
    _velocity.y = -std::abs(_velocity.y) * bounds.y;
  if (bounds.z != 0.0f)
    _velocity.z = -std::abs(_velocity.z) * bounds.z;

  // avoid position from going out of bounds
  glm::vec3 clampedPos = glm::clamp(_position, utils::world::INFERIOR_LIMIT,
                                    utils::world::SUPERIOR_LIMIT);

  // p1 = p0 + v * dt
  setPosition(clampedPos + _velocity * deltaTime);

  // realign with velocity
  setRotation(glm::rotation(glm::vec3(0.0f, 0.0f, -1.0f), glm::normalize(getVelocity())));
}

void MovableObject::setVelocity(const glm::vec3 &velocity) {
  this->_velocity = velocity;
}

glm::vec3 MovableObject::getVelocity() const { return this->_velocity; }

} // namespace properties
} // namespace tema2
