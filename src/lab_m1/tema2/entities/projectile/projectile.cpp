#include "projectile.hpp"
#include "glm/ext/quaternion_float.hpp"
#include "glm/ext/quaternion_geometric.hpp"
#include "glm/ext/quaternion_trigonometric.hpp"
#include "glm/geometric.hpp"
#include "glm/gtc/quaternion.hpp"
#include "tema2/properties/movable_object/movable_object.hpp"
#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/utils/colors/colors.hpp"
#include "tema2/utils/versors/versors.hpp"

namespace tema2 {
namespace entities {

unsigned int Projectile::projectileCount = 0;

Projectile::Projectile(const glm::vec3 &origin, const glm::vec3 &up,
                       const glm::vec3 &velocity)
    : MovableObject(velocity, PROJECTILE_RADIUS, true,
                    "projectile" + std::to_string(projectileCount++)),
      Renderable("parallelepiped", "VertexColor", utils::colors::LASER_GREEN) {
  setPosition(origin);
  setScale(glm::vec3(PROJECTILE_WIDTH, PROJECTILE_HEIGHT, PROJECTILE_DEPTH));

  // make it look towards the direction of the velocity
  glm::vec3 dir = glm::normalize(velocity);
  _rotation = glm::quatLookAt(dir, up);

  // object is rotated by 90 degrees along its local Y axis
  // so we fix that with another rotation
  glm::quat correction =
      glm::angleAxis(static_cast<float>(-M_PI_2), utils::versors::Y);
  _rotation = glm::normalize(_rotation * correction);
  _dirty = true;

  startFading(PROJECTILE_TTL);
}

void Projectile::render(const RenderFunction &renderFunc,
                        const RenderContext &ctx) const {
  renderFunc(_meshName, _shaderName, ctx.parentMatrix * getModelMatrix());
}

void Projectile::update(float deltaTime) {
  move(deltaTime);
  fade(deltaTime);
}

} // namespace entities
} // namespace tema2
