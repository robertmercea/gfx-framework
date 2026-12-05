#pragma once

namespace tema2 {
namespace properties {

class Fadable {
public:
  static constexpr float DEFAULT_TIME_TO_LIVE = 1.0f; // 1 second

  void fade(float deltaTime);
  void startFading();
  bool isFaded() const;
  float getFade() const;
protected:
  float _timeToLive = DEFAULT_TIME_TO_LIVE;
  bool _isFading = false;
};

}
}
