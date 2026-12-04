#pragma once

#include "glm/ext/vector_float3.hpp"
#include "tema2/utils/world/world.hpp"
namespace tema2 {
namespace utils {
namespace random {

float randomFloat(float minVal, float maxVal);
glm::vec3 randomVec3(const glm::vec3 &minBounds, const glm::vec3 &maxBounds);

inline glm::vec3 randomPosition() {
  return randomVec3(world::INFERIOR_LIMIT, world::SUPERIOR_LIMIT);
}

} // namespace random
} // namespace utils
} // namespace tema2
