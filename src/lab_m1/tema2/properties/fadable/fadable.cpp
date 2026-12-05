#include "fadable.hpp"
#include <algorithm>

namespace tema2 {
namespace properties {

void Fadable::startFading() { _isFading = true; }

void Fadable::startFading(float ttl) {
  _isFading = true;
  _timeToLive = ttl;
}

void Fadable::fade(float deltaTime) {
  if (!_isFading)
    return;

  _timeToLive = std::max(_timeToLive - deltaTime, 0.0f);
}

float Fadable::getRelativeFade() const {
  return _timeToLive / DEFAULT_TIME_TO_LIVE;
}

float Fadable::getAbsoluteFade() const { return _timeToLive; }

bool Fadable::isFaded() const { return _timeToLive <= 0.0f; }

} // namespace properties
} // namespace tema2
