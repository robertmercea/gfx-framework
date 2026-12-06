#pragma once

#include "tema2/properties/renderable/renderable.hpp"
#include "tema2/properties/world_object/world_object.hpp"

namespace tema2 {
namespace entities {

using namespace properties;

class Healthbar : public WorldObject {
public:
  static constexpr float MAX_HEALTH = 100.0f;
  static constexpr float MAX_WIDTH = 0.6f;
  static constexpr float HEIGHT = 0.04f;
  static constexpr float DEPTH = 0.01f;

  Healthbar();
  ~Healthbar() override;

  void setHealth(float amount);
  float getHealth() const;
  void render(const RenderFunction &renderFunc,
              const RenderContext &ctx) const override;

private:
  class BarSegment : public WorldObject, public Renderable {
  public:
    BarSegment(const std::string &meshName, const std::string &shaderName,
               const glm::vec3 &color, const std::string &name);
    void render(const RenderFunction &renderFunc,
                const RenderContext &ctx) const override;
  };

  float _health = MAX_HEALTH;
  BarSegment *_backgroundBar;
  BarSegment *_fillBar;
};

} // namespace entities
} // namespace tema2
