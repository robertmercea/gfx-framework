#pragma once

namespace tema2 {
namespace properties {

class Fadable {
public:
  static constexpr float DEFAULT_TIME_TO_LIVE = 1.0f; // 1 second

  void fade(float deltaTime);
  void startFading();
  void startFading(float ttl);
  bool isFaded() const;
  float getRelativeFade() const;
  float getAbsoluteFade() const;
protected:
  float _timeToLive = DEFAULT_TIME_TO_LIVE;
  bool _isFading = false;
};

}
}
