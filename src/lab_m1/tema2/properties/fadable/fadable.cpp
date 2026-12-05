#include "fadable.hpp"
#include <algorithm>

namespace tema2 {
namespace properties {

void Fadable::startFading() {
  _isFading = true;
}

void Fadable::fade(float deltaTime) {
  if (!_isFading) return;

  _timeToLive = std::max(_timeToLive - deltaTime, 0.0f);
}

float Fadable::getFade() const {
  return _timeToLive / DEFAULT_TIME_TO_LIVE;
}

bool Fadable::isFaded() const {
  return _timeToLive <= 0.0f;
}

}
}
