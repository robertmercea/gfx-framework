#include "boid.hpp"
#include "glm/geometric.hpp"
#include "tema2/entities/spaceship/body/body.hpp"
#include "tema2/entities/spaceship/cockpit/cockpit.hpp"
#include "tema2/entities/spaceship/thruster/thruster.hpp"
#include "tema2/entities/spaceship/wing/wing.hpp"
#include <cmath>

namespace tema2 {
namespace entities {

unsigned int Boid::boidCount = 0;

Boid::Boid(const glm::vec3 &origin, const glm::vec3 &velocity)
    : MovableObject(velocity, 0.0f, true,
                    "boid_" + std::to_string(boidCount++)) {
  // body @ local origin (0,0,0)
  body = new spaceship::Body("parallelepiped", "VertexColor",
                             glm::vec3(0.75f, 0.75f, 0.82f), BODY_HITBOX_RADIUS,
                             BODY_WIDTH, BODY_HEIGHT, BODY_DEPTH);
  body->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));

  cockpit =
      new spaceship::Cockpit("hemisphere", "VertexColor",
                             glm::vec3(0.2f, 0.7f, 0.95f), COCKPIT_RADIUS);
  cockpit->setPosition(glm::vec3(0.0f, COCKPIT_OFFSET_Y, COCKPIT_OFFSET_Z));
  cockpit->setRotation(glm::vec3(COCKPIT_ROTATION_X, 0.0f, 0.0f));

  leftWing = new spaceship::Wing("prism", "VertexColor",
                                 glm::vec3(0.85f, 0.25f, 0.25f),
                                 WING_LENGTH * 0.5f, WING_LENGTH, WING_HEIGHT);
  leftWing->setPosition(
      glm::vec3(-WING_OFFSET_X, WING_OFFSET_Y, WING_OFFSET_Z));
  leftWing->setRotation(glm::vec3(0.0f, 0.0f, LEFT_WING_ROTATION_Z));

  rightWing = new spaceship::Wing("prism", "VertexColor",
                                  glm::vec3(0.85f, 0.25f, 0.25f),
                                  WING_LENGTH * 0.5f, WING_LENGTH, WING_HEIGHT);
  rightWing->setPosition(
      glm::vec3(WING_OFFSET_X, WING_OFFSET_Y, WING_OFFSET_Z));
  rightWing->setRotation(glm::vec3(0.0f, 0.0f, RIGHT_WING_ROTATION_Z));

  leftThruster = new spaceship::Thruster(
      "cone", "VertexColor", glm::vec3(1.0f, 0.55f, 0.1f), THRUSTER_RADIUS,
      THRUSTER_RADIUS, THRUSTER_HEIGHT);
  leftThruster->setPosition(
      glm::vec3(-THRUSTER_OFFSET_X, 0.0f, THRUSTER_OFFSET_Z));

  rightThruster = new spaceship::Thruster(
      "cone", "VertexColor", glm::vec3(1.0f, 0.55f, 0.1f), THRUSTER_RADIUS,
      THRUSTER_RADIUS, THRUSTER_HEIGHT);
  rightThruster->setPosition(
      glm::vec3(THRUSTER_OFFSET_X, 0.0f, THRUSTER_OFFSET_Z));

  addComponent(body);
  addComponent(cockpit);
  addComponent(leftWing);
  addComponent(rightWing);
  addComponent(leftThruster);
  addComponent(rightThruster);

  // align the boid's forward axis (-Z) with its velocity vector before moving
  // to origin
  if (glm::length(velocity) > 0.0f) {
    glm::vec3 dir = glm::normalize(velocity);
    float yaw = std::atan2(-dir.x, -dir.z);
    float pitch = std::asin(glm::clamp(dir.y, -1.0f, 1.0f));
    setRotation(glm::vec3(pitch, yaw, 0.0f));
  }

  // setPosition propagates the world position and rotated offsets to all
  // components
  setPosition(origin);
}

Boid::~Boid() {
  delete body;
  delete cockpit;
  delete leftWing;
  delete rightWing;
  delete leftThruster;
  delete rightThruster;
  _components.clear();
}

void Boid::update(float deltaTime) {
  move(deltaTime);
  fade(deltaTime);
}

void Boid::render(const RenderFunction &renderFunc,
                  const RenderContext &ctx) const {
  for (const WorldObject *part : _components) {
    part->render(renderFunc, ctx);
  }
}

void Boid::handleCollision(const WorldObject &other) {
  const auto myPart = getCollisionObject(&other);
  if (!myPart) {
    return;
  }

  const WorldObject *otherPart = other.getComponents().empty()
                                     ? &other
                                     : other.getCollisionObject(myPart);
  if (!otherPart) {
    otherPart = &other;
  }

  glm::vec3 collisionVector = otherPart->getPosition() - myPart->getPosition();
  float dist = glm::length(collisionVector);
  if (dist <= 0.0001f) {
    return;
  }

  glm::vec3 collisionDirection = collisionVector / dist;
  float intersectionLength = myPart->getBoundingRadius() +
                             otherPart->getBoundingRadius() - dist;
  float marginOfError = std::max(intersectionLength * 0.05f, 0.02f);

  setPosition(getPosition() -
              collisionDirection * (intersectionLength + marginOfError));

  if (other.getName().find("projectile") != std::string::npos) {
    startFading();
  }

  // Ricochet away from the object and align nose (-Z) with the new velocity
  glm::vec3 newVel = glm::length(getVelocity()) * -collisionDirection;
  setVelocity(newVel);

  if (glm::length(newVel) > 0.0f) {
    glm::vec3 dir = glm::normalize(newVel);
    float yaw = std::atan2(-dir.x, -dir.z);
    float pitch = std::asin(glm::clamp(dir.y, -1.0f, 1.0f));
    setRotation(glm::vec3(pitch, yaw, 0.0f));
  }
}
} // namespace entities
} // namespace tema2
