#pragma once

#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/properties/world_object/world_object.hpp"

namespace tema2 {
namespace entities {

using namespace properties;

class Planet : public WorldObject, private Renderable {
public:
  Planet(float radius, const glm::vec3 &origin, const std::string &name, const glm::vec3 &color = glm::vec3(1, 1, 1));
  Planet(float radius, const glm::vec3 &origin, const std::string &name, const glm::vec3 &color, const Planet *primaryPlanet, const std::string &shaderName);

  void setOrbitVelocity(float velocity);
  void setOrbitPlane(const glm::vec3 &axis, float velocity);

  void render(const RenderFunction &renderFunc, const RenderContext &ctx) const override;
  void update(const float deltaTime);

private:
  const Planet *primaryPlanet;
  float orbitVelocity;
  float orbitAngle;
  glm::vec3 orbitAxis;
  glm::vec3 initialOffset;

  void rotateInOrbit(float deltaTime);
};

}
}
