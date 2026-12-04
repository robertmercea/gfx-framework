#pragma once

#include "glm/ext/vector_float3.hpp"

namespace tema2 {
namespace utils {
namespace colors {

// Basic colors
const auto WHITE = glm::vec3(1.0f, 1.0f, 1.0f);
const auto BLACK = glm::vec3(0.0f, 0.0f, 0.0f);
const auto GRAY = glm::vec3(0.5f, 0.5f, 0.5f);
const auto LIGHT_GRAY = glm::vec3(0.8f, 0.8f, 0.8f);
const auto DARK_GRAY = glm::vec3(0.25f, 0.25f, 0.25f);

// Primary and secondary colors
const auto RED = glm::vec3(1.0f, 0.0f, 0.0f);
const auto GREEN = glm::vec3(0.0f, 1.0f, 0.0f);
const auto BLUE = glm::vec3(0.0f, 0.0f, 1.0f);
const auto YELLOW = glm::vec3(1.0f, 1.0f, 0.0f);
const auto CYAN = glm::vec3(0.0f, 1.0f, 1.0f);
const auto MAGENTA = glm::vec3(1.0f, 0.0f, 1.0f);
const auto ORANGE = glm::vec3(1.0f, 0.5f, 0.0f);
const auto PURPLE = glm::vec3(0.55f, 0.2f, 0.85f);

// Space and solar system colors
const auto SUN_GOLD = glm::vec3(1.0f, 0.82f, 0.15f);
const auto MERCURY_GRAY = glm::vec3(0.65f, 0.62f, 0.6f);
const auto VENUS_SAND = glm::vec3(0.9f, 0.75f, 0.45f);
const auto EARTH_BLUE = glm::vec3(0.2f, 0.5f, 0.95f);
const auto MARS_RUST = glm::vec3(0.88f, 0.32f, 0.2f);
const auto JUPITER_TAN = glm::vec3(0.85f, 0.65f, 0.45f);
const auto SATURN_CREAM = glm::vec3(0.92f, 0.82f, 0.55f);
const auto URANUS_ICE = glm::vec3(0.45f, 0.85f, 0.92f);
const auto NEPTUNE_DEEP = glm::vec3(0.22f, 0.35f, 0.88f);
const auto MOON_SILVER = glm::vec3(0.8f, 0.8f, 0.82f);

// Spaceship and combat colors
const auto HULL_SILVER = glm::vec3(0.75f, 0.75f, 0.82f);
const auto COCKPIT_GLASS = glm::vec3(0.2f, 0.7f, 0.95f);
const auto WING_CRIMSON = glm::vec3(0.85f, 0.25f, 0.25f);
const auto THRUSTER_FLAME = glm::vec3(1.0f, 0.55f, 0.1f);
const auto ASTEROID_BROWN = glm::vec3(0.45f, 0.38f, 0.32f);
const auto LASER_GREEN = glm::vec3(0.2f, 1.0f, 0.35f);

} // namespace colors
} // namespace utils
} // namespace tema2
