#pragma once

#include "tema2/properties/fadable/fadable.hpp"
#include "tema2/properties/movable_object/movable_object.hpp"
#include "tema2/properties/world_object/world_object.hpp"

namespace tema2 {
namespace entities {

using namespace properties;

class Boid : public MovableObject, public Fadable {
public:
  // body
  static constexpr float BODY_HITBOX_RADIUS = 1.1f;
  static constexpr float BODY_WIDTH = 1.0f;
  static constexpr float BODY_HEIGHT = 1.0f;
  static constexpr float BODY_DEPTH = 2.4f;

  // cockpit
  static constexpr float COCKPIT_RADIUS = BODY_WIDTH * 0.5f;
  static constexpr float COCKPIT_OFFSET_Y = 0.0f;
  static constexpr float COCKPIT_OFFSET_Z = -BODY_DEPTH * 0.5f;
  static constexpr float COCKPIT_ROTATION_X = -M_PI_2;

  // wing
  static constexpr float WING_LENGTH = 1.3f;
  static constexpr float WING_HEIGHT = 0.5f;
  static constexpr float WING_OFFSET_X =
      BODY_WIDTH * 0.5f + (WING_LENGTH * 1.7320508f) / 6.0f;
  static constexpr float WING_OFFSET_Y = 0.05f;
  static constexpr float WING_OFFSET_Z = 0.25f;
  static constexpr float LEFT_WING_ROTATION_Z = -M_PI_2;
  static constexpr float RIGHT_WING_ROTATION_Z = M_PI_2;

  // thruster
  static constexpr float THRUSTER_RADIUS = 0.22f;
  static constexpr float THRUSTER_HEIGHT = 0.6f;
  static constexpr float THRUSTER_OFFSET_X = BODY_WIDTH * 0.28f;
  static constexpr float THRUSTER_OFFSET_Z =
      BODY_DEPTH * 0.5f + THRUSTER_HEIGHT * 0.75f;

  Boid(const glm::vec3 &origin, const glm::vec3 &velocity);
  ~Boid() override;

  Boid(const Boid &) = delete;
  Boid &operator=(const Boid &) = delete;

  void update(float deltaTime);
  void render(const RenderFunction &renderFunc,
              const RenderContext &ctx) const override;
  void handleCollision(const WorldObject &other) override;

private:
  static unsigned int boidCount;

  WorldObject *cockpit;
  WorldObject *body;
  WorldObject *leftWing, *rightWing;
  WorldObject *leftThruster, *rightThruster;
};

} // namespace entities
} // namespace tema2
