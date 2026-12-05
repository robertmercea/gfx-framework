#pragma once

#include "tema2/properties/fadable/fadable.hpp"
#include "tema2/properties/movable_object/movable_object.hpp"
#include "tema2/properties/renderable/renderable.hpp"

namespace tema2 {
namespace entities {

using namespace properties;

class Particle : public MovableObject, public Renderable, public Fadable {
public:
  Particle(const glm::vec3 &origin, const glm::vec3 &up, const glm::vec3 &velocity);
  void update(float deltaTime);
  void render(const RenderFunction &renderFunc, const RenderContext &ctx) const override;

private:
  static constexpr float PARTICLE_RADIUS = 0.25f;
  static unsigned int particleCount;
  glm::vec3 _initialScale;
};

}
}
