#include "healthbar.hpp"
#include "glm/common.hpp"
#include "tema2/utils/colors/colors.hpp"

namespace tema2 {
namespace entities {

Healthbar::BarSegment::BarSegment(const std::string &meshName,
                                  const std::string &shaderName,
                                  const glm::vec3 &color,
                                  const std::string &name)
    : WorldObject(0.0f, false, name), Renderable(meshName, shaderName, color) {}

void Healthbar::BarSegment::render(const RenderFunction &renderFunc,
                                   const RenderContext &ctx) const {
  renderFunc(_meshName, _shaderName, ctx.parentMatrix * getModelMatrix());
}

Healthbar::Healthbar() : WorldObject(0.0f, false, "healthbar") {
  _backgroundBar = new BarSegment("parallelepiped_gray", "VertexColor",
                                  utils::colors::RED, "healthbar_background");
  _backgroundBar->setScale(glm::vec3(MAX_WIDTH, HEIGHT, DEPTH));
  _backgroundBar->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));

  _fillBar = new BarSegment("parallelepiped_green", "VertexColor",
                            utils::colors::GREEN, "healthbar_fill");
  _fillBar->setScale(glm::vec3(MAX_WIDTH, HEIGHT, DEPTH));
  // place slightly closer to the camera (+Z in local camera space) to prevent z-fighting
  _fillBar->setPosition(glm::vec3(0.0f, 0.0f, 0.002f));

  addComponent(_backgroundBar);
  addComponent(_fillBar);
}

Healthbar::~Healthbar() {
  delete _backgroundBar;
  delete _fillBar;
  _components.clear();
}

void Healthbar::setHealth(float amount) {
  _health = glm::clamp(amount, 0.0f, MAX_HEALTH);
  float ratio = _health / MAX_HEALTH;

  float fillWidth = MAX_WIDTH * ratio;
  _fillBar->setScale(glm::vec3(fillWidth, HEIGHT, DEPTH));

  // anchor the fill bar to the left edge of the background bar
  float leftShift = (MAX_WIDTH - fillWidth) * 0.5f;
  _fillBar->setPosition(getPosition() + glm::vec3(-leftShift, 0.0f, 0.002f));
}

float Healthbar::getHealth() const { return _health; }

void Healthbar::render(const RenderFunction &renderFunc,
                       const RenderContext &ctx) const {
  for (const WorldObject *part : _components) {
    part->render(renderFunc, ctx);
  }
}

} // namespace entities
} // namespace tema2
