#pragma once

#include "glm/ext/vector_float3.hpp"

namespace tema2 {
namespace utils {
namespace world {

const auto INFERIOR_LIMIT = glm::vec3(-100.0f, -100.0f, -100.0f);
const auto SUPERIOR_LIMIT = glm::vec3(+100.0f, +100.0f, +100.0f);

glm::vec3 checkBounds(const glm::vec3 &position);

}
}
}
