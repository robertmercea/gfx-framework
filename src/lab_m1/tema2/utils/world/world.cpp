#include "world.hpp"

namespace tema2 {
namespace utils {
namespace world {

glm::vec3 checkBounds(const glm::vec3 &position) {
  glm::vec3 outOfBounds(0.0f);

  if (position.x > SUPERIOR_LIMIT.x) {
    outOfBounds.x = 1.0f;
  } else if (position.x < INFERIOR_LIMIT.x) {
    outOfBounds.x = -1.0f;
  }

  if (position.y > SUPERIOR_LIMIT.y) {
    outOfBounds.y = 1.0f;
  } else if (position.y < INFERIOR_LIMIT.y) {
    outOfBounds.y = -1.0f;
  }

  if (position.z > SUPERIOR_LIMIT.z) {
    outOfBounds.z = 1.0f;
  } else if (position.z < INFERIOR_LIMIT.z) {
    outOfBounds.z = -1.0f;
  }

  return outOfBounds;
}

} // namespace world
} // namespace utils
} // namespace tema2
