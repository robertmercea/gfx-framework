#pragma once

#include "tema2/properties/fadable/fadable.hpp"
#include "tema2/properties/movable_object/movable_object.hpp"
#include "tema2/properties/renderable/renderable.hpp"
namespace tema2 {
namespace entities {

using namespace properties;

class Projectile : public MovableObject, public Renderable, public Fadable {
public:
  Projectile(const glm::vec3 &origin, const glm::vec3 &up, const glm::vec3 &velocity);
  void update(float deltaTime);
  void render(const RenderFunction &renderFunc, const RenderContext &ctx) const override;

private:
  static constexpr float PROJECTILE_HEIGHT = 0.25f;
  static constexpr float PROJECTILE_WIDTH  = 0.10f;
  static constexpr float PROJECTILE_DEPTH  = 1.00f;
  static constexpr float PROJECTILE_RADIUS = PROJECTILE_WIDTH * 0.5f;
  static constexpr float PROJECTILE_TTL = 3.0f;
  static unsigned int projectileCount;
};

}
}
