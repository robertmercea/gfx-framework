
#include "particle.hpp"
#include "glm/ext/quaternion_float.hpp"
#include "glm/geometric.hpp"
#include "glm/gtc/quaternion.hpp"
#include "tema2/properties/movable_object/movable_object.hpp"
#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/utils/colors/colors.hpp"

namespace tema2 {
namespace entities {

unsigned int Particle::particleCount = 0;

Particle::Particle(const glm::vec3 &origin, const glm::vec3 &up,
                       const glm::vec3 &velocity)
    : MovableObject(velocity, PARTICLE_RADIUS, false,
                    "particle" + std::to_string(particleCount++)),
      Renderable("sphere", "VertexColor", utils::colors::ASTEROID_BROWN) {
  setPosition(origin);
  setScale(glm::vec3(PARTICLE_RADIUS));
  _initialScale = getScale();

  // make it look towards the direction of the velocity
  glm::vec3 dir = glm::normalize(velocity);
  _rotation = glm::quatLookAt(dir, up);
  _dirty = true;

  // as soon as it is born, it will begin to die.
  // rather poetic, is it not?
  startFading();
}

void Particle::render(const RenderFunction &renderFunc,
                        const RenderContext &ctx) const {
  renderFunc(_meshName, _shaderName, ctx.parentMatrix * getModelMatrix());
}

void Particle::update(float deltaTime) {
  move(deltaTime);
  fade(deltaTime);
  setScale(_initialScale * getRelativeFade());
}

} // namespace entities
} // namespace tema2
