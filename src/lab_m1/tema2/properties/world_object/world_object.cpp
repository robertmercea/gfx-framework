#include "world_object.hpp"
#include "glm/ext/quaternion_common.hpp"
#include "glm/ext/quaternion_trigonometric.hpp"
#include "glm/geometric.hpp"
#include "glm/gtc/quaternion.hpp"
#include "tema2/utils/transform/transform.hpp"

namespace tema2 {
namespace properties {

WorldObject::WorldObject(float boundingRadius, bool collisionEnabled, const std::string &name)
    : _modelMatrix(1.0f), _scale(1.0f, 1.0f, 1.0f), _position(0.0f, 0.0f, 0.0f),
      _rotation(1, 0, 0, 0), _dirty(true), _boundingRadius(boundingRadius),
      _collisionEnabled(collisionEnabled), _name(name) {}

// --- Transform ---

const glm::vec3 WorldObject::getPosition() const { return _position; }

const glm::vec3 WorldObject::getScale() const { return _scale; }

const glm::vec3 WorldObject::getRotation() const {
  return glm::eulerAngles(_rotation);
}

void WorldObject::setPosition(const glm::vec3 &position) {
  glm::vec3 delta = position - _position;
  _position = position;
  _dirty = true;

  for (WorldObject *c : _components) {
    if (c != this) {
      c->translate(delta);
    }
  }
}

void WorldObject::setScale(const glm::vec3 &scale) {
  _scale = scale;
  _dirty = true;
}

void WorldObject::setRotation(const glm::vec3 &radians) {
  glm::quat qY = glm::angleAxis(radians.y, glm::vec3(0.0f, 1.0f, 0.0f));
  glm::quat qX = glm::angleAxis(radians.x, glm::vec3(1.0f, 0.0f, 0.0f));
  glm::quat qZ = glm::angleAxis(radians.z, glm::vec3(0.0f, 0.0f, 1.0f));
  glm::quat newRot = glm::normalize(qY * qX * qZ);

  glm::quat worldDelta = glm::normalize(newRot * glm::conjugate(_rotation));
  _rotation = newRot;
  _dirty = true;

  for (WorldObject *c : _components) {
    if (c != this) {
      c->applyParentRotation(_position, worldDelta);
    }
  }
}
void WorldObject::setRotation(const glm::quat &quaternion) {
  auto newRotation = glm::normalize(quaternion);

  // qs' = qr' * conj(qr) * qs
  auto childRotation = glm::normalize(newRotation * glm::conjugate(_rotation));

  _rotation = newRotation;
  _dirty = true;

  for (const auto &c : _components) {
    c->applyParentRotation(getPosition(), childRotation);
  }
}


void WorldObject::scale(float amount) {
  _scale *= amount;
  _dirty = true;
}

void WorldObject::scale(float scaleX, float scaleY, float scaleZ) {
  _scale *= glm::vec3(scaleX, scaleY, scaleZ);
  _dirty = true;
}

void WorldObject::scale(const glm::vec3 &scale) {
  _scale *= scale;
  _dirty = true;
}

void WorldObject::rotateLocal(const glm::vec3 &rotation) {
  glm::quat qPitch = glm::angleAxis(rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
  glm::quat qYaw = glm::angleAxis(rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
  glm::quat qRoll = glm::angleAxis(rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
  glm::quat localDelta = glm::normalize(qYaw * qPitch * qRoll);

  // Convert local rotation delta into world-space delta around _position
  glm::quat worldDelta = glm::normalize(_rotation * localDelta * glm::conjugate(_rotation));
  _rotation = glm::normalize(worldDelta * _rotation);
  _dirty = true;

  for (WorldObject *c : _components) {
    if (c != this) {
      c->applyParentRotation(_position, worldDelta);
    }
  }
}

void WorldObject::rotateGlobal(const glm::vec3 &rotation) {
  glm::quat qPitch = glm::angleAxis(rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
  glm::quat qYaw = glm::angleAxis(rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
  glm::quat qRoll = glm::angleAxis(rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
  glm::quat worldDelta = glm::normalize(qYaw * qPitch * qRoll);

  _rotation = glm::normalize(worldDelta * _rotation);
  _dirty = true;

  for (WorldObject *c : _components) {
    if (c != this) {
      c->applyParentRotation(_position, worldDelta);
    }
  }
}

void WorldObject::applyParentRotation(const glm::vec3 &pivot,
                                      const glm::quat &worldDelta) {
  _position = pivot + (worldDelta * (_position - pivot));
  _rotation = glm::normalize(worldDelta * _rotation);
  _dirty = true;

  for (WorldObject *c : _components) {
    if (c != this) {
      c->applyParentRotation(pivot, worldDelta);
    }
  }
}

void WorldObject::translate(float translateX, float translateY,
                            float translateZ) {
  translate(glm::vec3(translateX, translateY, translateZ));
}

void WorldObject::translate(const glm::vec3 &offset) {
  _position += offset;
  _dirty = true;

  for (WorldObject *c : _components) {
    if (c != this) {
      c->translate(offset);
    }
  }
}

glm::vec3 WorldObject::getForward() const {
  return glm::normalize(_rotation * glm::vec3(0.0f, 0.0f, -1.0f));
}

glm::vec3 WorldObject::getUp() const {
  return glm::normalize(_rotation * glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::vec3 WorldObject::getRight() const {
  return glm::normalize(_rotation * glm::vec3(1.0f, 0.0f, 0.0f));
}

const glm::mat4 &WorldObject::getModelMatrix() const {
  if (_dirty) {
    _modelMatrix = glm::mat4(1.0f);
    _modelMatrix *=
        utils::transform::translate(_position.x, _position.y, _position.z);
    _modelMatrix *= glm::mat4_cast(_rotation);
    _modelMatrix *= utils::transform::scale(_scale.x, _scale.y, _scale.z);
    _dirty = false;
  }
  return _modelMatrix;
}

// --- Collision ---

const glm::vec3 &WorldObject::getCollisionCenter() const { return _position; }

float WorldObject::getBoundingRadius() const { return _boundingRadius; }

void WorldObject::setBoundingRadius(float r) { _boundingRadius = r; }

bool WorldObject::isCollisionEnabled() const { return _collisionEnabled; }

void WorldObject::setCollisionEnabled(bool enabled) {
  _collisionEnabled = enabled;
}

const WorldObject *WorldObject::getCollisionObject(const WorldObject *other) const {
  if (!isCollisionEnabled() || !other->isCollisionEnabled()) {
    return nullptr;
  }

  const auto &otherComponents = other->getComponents();
  const auto &thisComponents = this->getComponents();

  if (otherComponents.empty() && thisComponents.empty()) {
    // primitive collision
    const float radiusSum = this->getBoundingRadius() + other->getBoundingRadius();
    const glm::vec3 diff = getCollisionCenter() - other->getCollisionCenter();

    bool isCollision = glm::dot(diff, diff) <= (radiusSum * radiusSum);
    
    return isCollision ? other : nullptr;
  }

  if (!otherComponents.empty() && thisComponents.empty()) {
    // primitive - non-primitive collision
    for (const auto &c : otherComponents) {
      if (!c->isCollisionEnabled()) continue;

      if (c->getCollisionObject(this)) return c;
    }
  }

  if (otherComponents.empty() && !thisComponents.empty()) {
    // non-primitive - primitive collision
    for (const auto &c : thisComponents) {
      if (!c->isCollisionEnabled()) continue;

      if (c->getCollisionObject(other)) return c;
    }
  }

  // non-primitive - non-primitive collision
  for (const auto &ct : thisComponents) {
    if (!ct->isCollisionEnabled()) continue;

    for (const auto &co : otherComponents) {
      if (!co->isCollisionEnabled()) continue;

      if (ct->getCollisionObject(co)) return ct;
    }
  }

  return nullptr;
}

void WorldObject::handleCollision(const WorldObject &other) {} // default: do nothing

// --- Hierarchy ---

const std::vector<WorldObject *> &WorldObject::getComponents() const {
  return _components;
}

void WorldObject::addComponent(WorldObject *component) {
  if (component) {
    _components.push_back(component);
  }
}

// --- Name ---
const std::string &WorldObject::getName() const {
  return _name;
}

void WorldObject::setName(std::string newName) {
  _name = newName;
}

} // namespace properties
} // namespace tema2
