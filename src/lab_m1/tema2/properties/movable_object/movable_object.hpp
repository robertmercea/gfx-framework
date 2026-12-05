#pragma once

#include "glm/ext/vector_float3.hpp"
#include "tema2/properties/world_object/world_object.hpp"

namespace tema2 {
namespace properties {

class MovableObject : public WorldObject {
public:
  MovableObject(const glm::vec3 &velocity, float hitboxRadius, bool collisionsEnabled, const std::string &name);

  void move(float deltaTime);
  glm::vec3 getVelocity() const;
  void setVelocity(const glm::vec3 &velocity);

protected:
  glm::vec3 _velocity = glm::vec3(0.0f);
};

}
}
