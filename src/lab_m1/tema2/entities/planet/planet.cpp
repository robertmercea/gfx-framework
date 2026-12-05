#include "planet.hpp"
#include "glm/ext/vector_float3.hpp"

namespace tema2 {
namespace entities {

Planet::Planet(float radius, const glm::vec3 &origin, const std::string &name, const glm::vec3 &color,
               const Planet *primaryPlanet, const std::string &shaderName)
    : WorldObject(radius, true, name),
      Renderable("sphere", shaderName, color),
      primaryPlanet(primaryPlanet),
      orbitVelocity(0.0f),
      orbitAngle(0.0f),
      orbitAxis(0.0f, 1.0f, 0.0f),
      initialOffset(0.0f) {
  setPosition(origin);
  setScale(glm::vec3(radius));

  if (primaryPlanet) {
    initialOffset = origin - primaryPlanet->getPosition();
  }
}
Planet::Planet(float radius, const glm::vec3 &origin, const std::string &name, const glm::vec3 &color)
    : Planet(radius, origin, name, color, nullptr, "VertexColor") {}

void Planet::setOrbitVelocity(float velocity) { orbitVelocity = velocity; }

void Planet::setOrbitPlane(const glm::vec3 &axis, float velocity) {
  orbitAxis = glm::normalize(axis);
  orbitVelocity = velocity;
}

void Planet::update(float deltaTime) {
  // rotation around Primary planet
  rotateInOrbit(deltaTime);
}

void Planet::render(const RenderFunction &renderFunc,
                    const RenderContext &ctx) const {
  renderFunc(_meshName, _shaderName, ctx.parentMatrix * getModelMatrix());
}

void Planet::rotateInOrbit(float deltaTime) {
  if (!primaryPlanet) {
    return;
  }

  orbitAngle += orbitVelocity * deltaTime;
  glm::quat qOrbit = glm::angleAxis(orbitAngle, orbitAxis);

  setPosition(primaryPlanet->getPosition() + (qOrbit * initialOffset));
}
} // namespace entities
} // namespace tema2
