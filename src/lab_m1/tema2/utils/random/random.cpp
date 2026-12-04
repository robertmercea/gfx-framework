#include "random.hpp"
#include <random>

namespace tema2 {
namespace utils {
namespace random {

float randomFloat(float minVal, float maxVal) {
  static std::mt19937 rng(std::random_device{}());
  std::uniform_real_distribution<float> dist(minVal, maxVal);
  return dist(rng);
}

glm::vec3 randomVec3(const glm::vec3 &minBounds, const glm::vec3 &maxBounds) {
  return glm::vec3(randomFloat(minBounds.x, maxBounds.x),
                   randomFloat(minBounds.y, maxBounds.y),
                   randomFloat(minBounds.z, maxBounds.z));
}

} // namespace random
} // namespace utils
} // namespace tema2
