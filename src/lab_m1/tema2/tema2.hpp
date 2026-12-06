
#pragma once

#include "components/simple_scene.h"
#include "tema2/entities/asteroid/asteroid.hpp"
#include "tema2/entities/boid/boid.hpp"
#include "tema2/entities/healthbar/healthbar.hpp"
#include "tema2/entities/particle/particle.hpp"
#include "tema2/entities/planet/planet.hpp"
#include "tema2/entities/projectile/projectile.hpp"
#include "tema2/entities/spaceship/spaceship.hpp"
#include "tema2/properties/world_object/world_object.hpp"

namespace m1 {
using namespace tema2;

class Tema2 : public gfxc::SimpleScene {
public:
  Tema2();
  ~Tema2();

  void Init() override;

private:
  void FrameStart() override;
  void Update(float deltaTimeSeconds) override;
  void FrameEnd() override;

  void RenderMesh(Mesh *mesh, Shader *shader,
                  const glm::mat4 &modelMatrix) override;

  void OnInputUpdate(float deltaTime, int mods) override;
  void OnKeyPress(int key, int mods) override;
  void OnKeyRelease(int key, int mods) override;
  void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
  void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
  void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
  void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
  void OnWindowResize(int width, int height) override;

  // == my functions begin here ==
  void InitPrimitives();
  void InitPlanets();
  void InitAsteroids();
  void InitCustomShaders();
  void InitBoids();
  void UpdateShipAndCamera(float deltaTime, int mods);
  void HandleProjectileCollisions();
  void RenderScene(float deltaTime, properties::RenderContext ctx);
  void GenerateParticleExplosion(const glm::vec3 &origin);
  void CleanupFaded();
  void CustomCameraUpdate(float deltaTime, int mods);
  void CustomCameraOnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY);
  void RenderHealthbar(const properties::RenderContext &ctx);

protected:
  bool isSpectatorMode = false;
  entities::Spaceship *spaceship;
  entities::Healthbar *healthbar;
  std::vector<entities::Planet*> planets;
  std::vector<entities::Asteroid*> asteroids;
  std::vector<entities::Projectile*> projectiles;
  std::vector<entities::Particle*> particles;
  std::vector<entities::Boid*> boids;
  std::vector<entities::WorldObject*> objects;
  properties::RenderFunction RenderByName;

};
} // namespace m1
