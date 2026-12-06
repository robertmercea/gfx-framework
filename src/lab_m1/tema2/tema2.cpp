#include "tema2.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/geometric.hpp"
#include "tema2/entities/asteroid/asteroid.hpp"
#include "tema2/entities/boid/boid.hpp"
#include "tema2/entities/healthbar/healthbar.hpp"
#include "tema2/entities/particle/particle.hpp"
#include "tema2/entities/planet/planet.hpp"
#include "tema2/entities/projectile/projectile.hpp"
#include "tema2/entities/spaceship/spaceship.hpp"
#include "tema2/primitives/primitives.hpp"
#include "tema2/properties/world_object/world_object.hpp"
#include "tema2/utils/random/random.hpp"
#include "tema2/utils/versors/versors.hpp"
#include "tema2/utils/colors/colors.hpp"
#include <algorithm>
#include <string>

using namespace std;
using namespace m1;

Tema2::Tema2() {}

Tema2::~Tema2() {}

void Tema2::Init() {
  window->DisablePointer();

  RenderByName = [this](const std::string &meshName,
                        const std::string &shaderName,
                        const glm::mat4 &modelMatrix) {
    auto meshIt = meshes.find(meshName);
    auto shaderIt = shaders.find(shaderName);

    if (meshIt == meshes.end() || shaderIt == shaders.end()) {
      return;
    }

    RenderMesh(meshIt->second, shaderIt->second, modelMatrix);
  };

  InitPrimitives();
  InitCustomShaders();
  InitPlanets();
  InitAsteroids();
  InitBoids();

  auto camera = GetSceneCamera();
  camera->SetPosition(glm::vec3(0, 2, 3.5f));

  spaceship = new entities::Spaceship();
  objects.push_back(spaceship);

  healthbar = new entities::Healthbar();
}

void Tema2::FrameStart() {
  // Clears the color buffer (using the previously set color) and depth buffer
  glClearColor(0, 0, 0, 1);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glm::ivec2 resolution = window->GetResolution();
  // Sets the screen area where to draw
  glViewport(0, 0, resolution.x, resolution.y);
}

void Tema2::Update(float deltaTimeSeconds) {
  properties::RenderContext defaultContext;
  defaultContext.parentMatrix = glm::mat4(1.0f);

  // spaceship, asteroid and planet collision
  for (int i = 0; i < objects.size() - 1; i++) {
    for (int j = i + 1; j < objects.size(); j++) {
      const auto &o1 = objects[i];
      const auto &o2 = objects[j];

      // if objects dont collide, both will return early
      // else, they will invoke their internal collision handlers
      o1->handleCollision(*o2);
      o2->handleCollision(*o1);
    }
  }

  RenderHealthbar(defaultContext);
  healthbar->render(RenderByName, defaultContext);
  healthbar->setHealth(spaceship->getHealth());

  if (!isSpectatorMode) {
    spaceship->render(RenderByName, defaultContext);
    spaceship->update(deltaTimeSeconds);
  }

  if (!isSpectatorMode && spaceship->isDead()) {
    isSpectatorMode = true;
    GetSceneCamera()->SetRotation(glm::vec3(0));
    objects.erase(std::find(objects.begin(), objects.end(), spaceship));
  }

  RenderScene(deltaTimeSeconds, defaultContext);
  HandleProjectileCollisions();
  CleanupFaded();
}

void Tema2::FrameEnd() {
  DrawCoordinateSystem();
}

void Tema2::RenderMesh(Mesh *mesh, Shader *shader,
                       const glm::mat4 &modelMatrix) {
  if (!mesh || !shader || !shader->program)
    return;

  // Render an object using the specified shader and the specified position
  shader->Use();
  glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE,
                     glm::value_ptr(GetSceneCamera()->GetViewMatrix()));
  glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE,
                     glm::value_ptr(GetSceneCamera()->GetProjectionMatrix()));
  glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE,
                     glm::value_ptr(modelMatrix));

  mesh->Render();
}

/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */

void Tema2::OnInputUpdate(float deltaTime, int mods) {
  if (isSpectatorMode) {
    CustomCameraUpdate(deltaTime, mods);
  } else {
    properties::RenderContext defaultContext;
    defaultContext.parentMatrix = glm::mat4(1.0f);
    UpdateShipAndCamera(deltaTime, mods); 
    RenderHealthbar(defaultContext);
  }
}

void Tema2::OnKeyPress(int key, int mods) {
  if (!isSpectatorMode && key == GLFW_KEY_SPACE) {
    auto shipPos = spaceship->getPosition();
    auto shipDir = spaceship->getForward();
    auto up = spaceship->getUp();
    auto projOrigin = shipPos + shipDir * 2.50f;

    entities::Projectile *projectile = new entities::Projectile(projOrigin, up, shipDir * 20.0f);
    projectiles.push_back(projectile);
  }

  if (isSpectatorMode && key == GLFW_KEY_R) {
    isSpectatorMode = false;
    spaceship->revive();
    objects.push_back(spaceship);
  }
}

void Tema2::OnKeyRelease(int key, int mods) {}

void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
  if (isSpectatorMode) {
    CustomCameraOnMouseMove(mouseX, mouseY, deltaX, deltaY);
  } else {
    spaceship->onMouseMove(window, mouseX, mouseY, deltaX, deltaY);
  }
}

void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {}

void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {}

void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {}

void Tema2::OnWindowResize(int width, int height) {}

void Tema2:: InitPrimitives() {
{
  Mesh *mesh = primitives::createParallelepiped(
      "parallelepiped", 1.0f, 1.0f, 1.0f, glm::vec3(0.75f, 0.75f, 0.82f));
  meshes[mesh->GetMeshID()] = mesh;
}

{
  Mesh *mesh = primitives::createParallelepiped(
      "parallelepiped_green", 1.0f, 1.0f, 1.0f, utils::colors::GREEN);
  meshes[mesh->GetMeshID()] = mesh;
}

{
  Mesh *mesh = primitives::createParallelepiped(
      "parallelepiped_gray", 1.0f, 1.0f, 1.0f, utils::colors::DARK_GRAY);
  meshes[mesh->GetMeshID()] = mesh;
}

{
  Mesh *mesh = primitives::createSphere(
      "hemisphere", 1.0f, glm::vec3(0.2f, 0.7f, 0.95f), true);
  meshes[mesh->GetMeshID()] = mesh;
}

{
  Mesh *mesh = primitives::createSphere(
      "sphere", 1.0f, glm::vec3(0.2f, 0.7f, 0.95f), false);
  meshes[mesh->GetMeshID()] = mesh;
}

{
  Mesh *mesh = primitives::createTriangularPrism(
      "prism", 1.0f, 1.0f, glm::vec3(0.85f, 0.25f, 0.25f));
  meshes[mesh->GetMeshID()] = mesh;
}

{
  Mesh *mesh = primitives::createCone(
      "cone", 1.0f, 1.0f, glm::vec3(1.0f, 0.55f, 0.1f));
  meshes[mesh->GetMeshID()] = mesh;
}
}

void Tema2::InitPlanets() {
  // Sun (center of system)
  auto *sun = new entities::Planet(8.0f, glm::vec3(5.0f, 7.0f, 2.0f), "sun",
                                   glm::vec3(1.0f, 0.8f, 0.1f), nullptr, "Sun");
  planets.push_back(sun);
  objects.push_back(sun);

  const glm::vec3 sunPos = sun->getPosition();

  // Mercury + Mariner
  auto *mercury = new entities::Planet(0.8f, sunPos + glm::vec3(14.0f, 0.0f, 0.0f), "planet_mercury",
                                       glm::vec3(0.65f, 0.62f, 0.6f), sun, "Mercury");
  mercury->setOrbitPlane(glm::vec3(0.0f, 1.0f, 0.0f), 1.2f);
  planets.push_back(mercury);
  objects.push_back(mercury);

  glm::vec3 marinerAxis = glm::normalize(glm::vec3(0.5f, 0.85f, 0.0f));
  glm::vec3 marinerOffset = glm::vec3(0.0f, 0.0f, 2.0f);
  auto *mariner = new entities::Planet(0.2f, mercury->getPosition() + marinerOffset, "planet_mariner",
                                       glm::vec3(0.8f, 0.8f, 0.8f), mercury, "GenericPlanet");
  mariner->setOrbitPlane(marinerAxis, 3.5f);
  planets.push_back(mariner);
  objects.push_back(mariner);

  // Venus + Neith (historical hypothetical moon of Venus)
  auto *venus = new entities::Planet(1.4f, sunPos + glm::vec3(22.0f, 0.0f, 0.0f), "planet_venus",
                                     glm::vec3(0.9f, 0.75f, 0.45f), sun, "GenericPlanet");
  venus->setOrbitPlane(glm::vec3(0.0f, 1.0f, 0.0f), 0.95f);
  planets.push_back(venus);
  objects.push_back(venus);

  glm::vec3 neithAxis = glm::normalize(glm::vec3(0.0f, 0.9f, 0.4f));
  glm::vec3 neithOffset = glm::vec3(2.5f, 0.0f, 0.0f);
  auto *neith = new entities::Planet(0.25f, venus->getPosition() + neithOffset, "planet_neith",
                                     glm::vec3(0.85f, 0.8f, 0.7f), venus, "GenericPlanet");
  neith->setOrbitPlane(neithAxis, 3.0f);
  planets.push_back(neith);
  objects.push_back(neith);

  // Earth + Moon
  auto *earth = new entities::Planet(1.6f, sunPos + glm::vec3(32.0f, 0.0f, 0.0f), "planet_earth",
                                     glm::vec3(0.2f, 0.5f, 0.95f), sun, "Earth");
  earth->setOrbitPlane(glm::vec3(0.0f, 1.0f, 0.0f), 0.75f);
  planets.push_back(earth);
  objects.push_back(earth);

  glm::vec3 moonAxis = glm::normalize(glm::vec3(0.09f, 0.996f, 0.0f));
  glm::vec3 moonOffset = glm::vec3(0.0f, 0.0f, 3.0f);
  auto *moon = new entities::Planet(0.42f, earth->getPosition() + moonOffset, "planet_moon",
                                    glm::vec3(0.8f, 0.8f, 0.82f), earth, "GenericPlanet");
  moon->setOrbitPlane(moonAxis, 2.8f);
  planets.push_back(moon);
  objects.push_back(moon);

  // Mars + Phobos & Deimos
  auto *mars = new entities::Planet(1.2f, sunPos + glm::vec3(42.0f, 0.0f, 0.0f), "planet_mars",
                                    glm::vec3(0.88f, 0.32f, 0.2f), sun, "GenericPlanet");
  mars->setOrbitPlane(glm::vec3(0.0f, 1.0f, 0.0f), 0.6f);
  planets.push_back(mars);
  objects.push_back(mars);

  glm::vec3 phobosAxis = glm::normalize(glm::vec3(0.15f, 0.98f, 0.0f));
  glm::vec3 phobosOffset = glm::vec3(0.0f, 0.0f, 2.2f);
  auto *phobos = new entities::Planet(0.22f, mars->getPosition() + phobosOffset, "planet_phobos",
                                      glm::vec3(0.6f, 0.55f, 0.5f), mars, "GenericPlanet");
  phobos->setOrbitPlane(phobosAxis, 3.4f);
  planets.push_back(phobos);
  objects.push_back(phobos);

  glm::vec3 deimosAxis = glm::normalize(glm::vec3(0.0f, 0.95f, -0.3f));
  glm::vec3 deimosOffset = glm::vec3(3.3f, 0.0f, 0.0f);
  auto *deimos = new entities::Planet(0.18f, mars->getPosition() + deimosOffset, "planet_deimos",
                                      glm::vec3(0.7f, 0.65f, 0.6f), mars, "GenericPlanet");
  deimos->setOrbitPlane(deimosAxis, 2.4f);
  planets.push_back(deimos);
  objects.push_back(deimos);

  // Jupiter + Io & Europa
  auto *jupiter = new entities::Planet(3.6f, sunPos + glm::vec3(58.0f, 0.0f, 0.0f), "planet_jupiter",
                                       glm::vec3(0.85f, 0.65f, 0.45f), sun, "GenericPlanet");
  jupiter->setOrbitPlane(glm::vec3(0.0f, 1.0f, 0.0f), 0.4f);
  planets.push_back(jupiter);
  objects.push_back(jupiter);

  glm::vec3 ioAxis = glm::normalize(glm::vec3(0.0f, 1.0f, 0.0f));
  glm::vec3 ioOffset = glm::vec3(5.2f, 0.0f, 0.0f);
  auto *io = new entities::Planet(0.45f, jupiter->getPosition() + ioOffset, "planet_io",
                                  glm::vec3(0.95f, 0.85f, 0.25f), jupiter, "GenericPlanet");
  io->setOrbitPlane(ioAxis, 2.6f);
  planets.push_back(io);
  objects.push_back(io);

  glm::vec3 europaAxis = glm::normalize(glm::vec3(0.2f, 0.98f, 0.0f));
  glm::vec3 europaOffset = glm::vec3(0.0f, 0.0f, 7.0f);
  auto *europa = new entities::Planet(0.4f, jupiter->getPosition() + europaOffset, "planet_europa",
                                      glm::vec3(0.85f, 0.82f, 0.78f), jupiter, "GenericPlanet");
  europa->setOrbitPlane(europaAxis, 2.0f);
  planets.push_back(europa);
  objects.push_back(europa);

  // Saturn + Titan
  auto *saturn = new entities::Planet(3.0f, sunPos + glm::vec3(76.0f, 0.0f, 0.0f), "planet_saturn",
                                      glm::vec3(0.92f, 0.82f, 0.55f), sun, "GenericPlanet");
  saturn->setOrbitPlane(glm::vec3(0.0f, 1.0f, 0.0f), 0.3f);
  planets.push_back(saturn);
  objects.push_back(saturn);

  glm::vec3 titanAxis = glm::normalize(glm::vec3(0.0f, 0.9f, 0.43f));
  glm::vec3 titanOffset = glm::vec3(5.2f, 0.0f, 0.0f);
  auto *titan = new entities::Planet(0.55f, saturn->getPosition() + titanOffset, "planet_titan",
                                     glm::vec3(0.9f, 0.65f, 0.3f), saturn, "GenericPlanet");
  titan->setOrbitPlane(titanAxis, 2.1f);
  planets.push_back(titan);
  objects.push_back(titan);

  // Uranus + Titania
  auto *uranus = new entities::Planet(2.2f, sunPos + glm::vec3(92.0f, 0.0f, 0.0f), "planet_uranus",
                                      glm::vec3(0.45f, 0.85f, 0.92f), sun, "GenericPlanet");
  uranus->setOrbitPlane(glm::vec3(0.0f, 1.0f, 0.0f), 0.22f);
  planets.push_back(uranus);
  objects.push_back(uranus);

  // Titania has a nearly vertical (98-degree) orbit matching Uranus's axial tilt
  glm::vec3 titaniaAxis = glm::normalize(glm::vec3(0.99f, -0.14f, 0.0f));
  glm::vec3 titaniaOffset = glm::vec3(0.0f, 0.0f, 3.8f);
  auto *titania = new entities::Planet(0.38f, uranus->getPosition() + titaniaOffset, "planet_titania",
                                       glm::vec3(0.75f, 0.78f, 0.8f), uranus, "GenericPlanet");
  titania->setOrbitPlane(titaniaAxis, 2.2f);
  planets.push_back(titania);
  objects.push_back(titania);

  // Neptune + Triton
  auto *neptune = new entities::Planet(2.1f, sunPos + glm::vec3(106.0f, 0.0f, 0.0f), "planet_neptune",
                                       glm::vec3(0.22f, 0.35f, 0.88f), sun, "GenericPlanet");
  neptune->setOrbitPlane(glm::vec3(0.0f, 1.0f, 0.0f), 0.16f);
  planets.push_back(neptune);
  objects.push_back(neptune);

  // Triton has a tilted, retrograde orbit (negative angular velocity)
  glm::vec3 tritonAxis = glm::normalize(glm::vec3(0.4f, 0.91f, 0.0f));
  glm::vec3 tritonOffset = glm::vec3(0.0f, 0.0f, 3.6f);
  auto *triton = new entities::Planet(0.42f, neptune->getPosition() + tritonOffset, "planet_triton",
                                      glm::vec3(0.82f, 0.72f, 0.75f), neptune, "GenericPlanet");
  triton->setOrbitPlane(tritonAxis, -2.3f);
  planets.push_back(triton);
  objects.push_back(triton);
}

void Tema2::InitAsteroids() {
  const unsigned int NUM_ASTEROIDS = 50;

  for (int i = 0; i < NUM_ASTEROIDS; i++) {
    entities::Asteroid *asteroid = new entities::Asteroid();
    asteroids.push_back(asteroid);
    objects.push_back(asteroid);
  }
}

void Tema2::InitBoids() {
  const unsigned int NUM_BOIDS = 10;

  for (unsigned int i = 0; i < NUM_BOIDS; i++) {
    glm::vec3 origin = utils::random::randomPosition();

    glm::vec3 dir = glm::normalize(glm::vec3(
        utils::random::randomFloat(-1.0f, 1.0f),
        utils::random::randomFloat(-1.0f, 1.0f),
        utils::random::randomFloat(-1.0f, 1.0f)));

    float speed = utils::random::randomFloat(4.0f, 10.0f);
    glm::vec3 velocity = dir * speed;

    entities::Boid *boid = new entities::Boid(origin, velocity);
    boids.push_back(boid);
    objects.push_back(boid);
  }
}

void Tema2::UpdateShipAndCamera(float deltaTime, int mods) {
  spaceship->onInputUpdate(window, deltaTime, mods);

  auto camera = GetSceneCamera();
  const glm::vec3 shipPos = spaceship->getPosition();
  const glm::vec3 shipUp = spaceship->getUp();
  const glm::vec3 newCameraPos =
      shipPos - 10.0f * spaceship->getForward() + 2.5f * shipUp;

  // build view matrix looking at the ship (or slightly ahead of the cockpit),
  // then invert it to get the camera's world transform
  glm::mat4 viewMatrix = glm::lookAt(newCameraPos, shipPos, shipUp);
  glm::mat4 camWorldMatrix = glm::inverse(viewMatrix);

  camera->SetPosition(newCameraPos);
  camera->SetRotation(glm::quat_cast(camWorldMatrix));
  camera->Update();
}

void Tema2::InitCustomShaders() {
    {
        Shader *shader = new Shader("Sun");
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "planets", "sun", "sun.vs.glsl"),
                          GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "planets", "sun", "sun.fs.glsl"),
                          GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader *shader = new Shader("Mercury");
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "planets", "mercury", "mercury.vs.glsl"),
                          GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "planets", "mercury", "mercury.fs.glsl"),
                          GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader *shader = new Shader("Earth");
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "planets", "earth", "earth.vs.glsl"),
                          GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "planets", "earth", "earth.fs.glsl"),
                          GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader *shader = new Shader("GenericPlanet");
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "planets", "generic", "generic.vs.glsl"),
                          GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "planets", "generic", "generic.fs.glsl"),
                          GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader *shader = new Shader("AsteroidShape1");
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "asteroids", "shape1", "shape1.vs.glsl"),
                          GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "asteroids", "shape1", "shape1.fs.glsl"),
                          GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader *shader = new Shader("AsteroidShape2");
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "asteroids", "shape2", "shape2.vs.glsl"),
                          GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "asteroids", "shape2", "shape2.fs.glsl"),
                          GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader *shader = new Shader("AsteroidShape3");
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "asteroids", "shape3", "shape3.vs.glsl"),
                          GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src",
                                    "lab_m1", "tema2", "shaders", "asteroids", "shape3", "shape3.fs.glsl"),
                          GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }
}

void Tema2::GenerateParticleExplosion(const glm::vec3 &origin) {
  for (int i = 0; i < 100; i++) {
    const glm::vec3 velocity = glm::vec3(
      utils::random::randomFloat(-6.0f, 6.0f),
      utils::random::randomFloat(-6.0f, 6.0f),
      utils::random::randomFloat(-6.0f, 6.0f)
    );
    entities::Particle *p = new entities:: Particle(origin, utils::versors::Y, velocity);
    particles.push_back(p);
  }
}

void Tema2::CleanupFaded() {
  for (int i = 0; i < particles.size(); i++) {
    auto &p = particles[i];
    if (p->isFaded()) {
      particles.erase(particles.begin() + i);
    }
  }

  for (int i = 0; i < projectiles.size(); i++) {
    auto &p = projectiles[i];
    if (p->isFaded()) {
      projectiles.erase(projectiles.begin() + i);
    }
  }
  
  for (int i = 0; i < boids.size(); i++) {
    auto &b = boids[i];
    if (b->isFaded()) {
      boids.erase(boids.begin() + i);
    }
  }

  /*
  for (int i = 0; i < asteroids.size(); i++) {
    auto &p = asteroids[i];
    if (p->isFaded()) {
      asteroids.erase(asteroids.begin() + i);
    }
  }
  */
}

void Tema2::HandleProjectileCollisions() {
  if (projectiles.empty()) return;

  // asteroid collisions
  for (int i = 0; i < projectiles.size(); i++) {
    entities::Projectile *p = projectiles[i];
    for (int j = 0; j < asteroids.size(); j++) {
      entities::Asteroid *a = asteroids[j];

      if (p->getCollisionObject(a) != nullptr) {
        GenerateParticleExplosion(a->getPosition());
        projectiles.erase(projectiles.begin() + i);
        asteroids.erase(asteroids.begin() + j);
        objects.erase(std::find(objects.begin(), objects.end(), a));
        delete p;
        delete a;
        break;
      }
    }
  }

  // planet collisions
  for (int i = 0; i < projectiles.size(); i++) {
    entities::Projectile *p = projectiles[i];

    for (int j = 0; j < planets.size(); j++) {
      entities::Planet *a = planets[j];

      if (p->getCollisionObject(a) != nullptr) {
        projectiles.erase(projectiles.begin() + i);
        delete p;
        break;
      }
    }
  }

  // boid collisions
  for (int i = 0; i < projectiles.size(); i++) {
    entities::Projectile *p = projectiles[i];
    for (int j = 0; j < boids.size(); j++) {
      entities::Boid *a = boids[j];

      if (p->getCollisionObject(a) != nullptr) {
        GenerateParticleExplosion(a->getPosition());
        projectiles.erase(projectiles.begin() + i);
        boids.erase(boids.begin() + j);
        objects.erase(std::find(objects.begin(), objects.end(), a));
        delete p;
        delete a;
        break;
      }
    }
  }
}

void Tema2::RenderScene(float deltaTime, properties::RenderContext ctx) {
  for (const auto &p : planets) {
    p->update(deltaTime);
    p->render(RenderByName, ctx);
  }

  for (const auto &a : asteroids) {
    a->update(deltaTime);
    a->render(RenderByName, ctx);
  }

  if (!projectiles.empty()) {
    for (const auto &p : projectiles) {
      p->update(deltaTime);
      p->render(RenderByName, ctx);
    }
  }

  if (!particles.empty()) {
    for (const auto &p : particles) {
      p->update(deltaTime);
      p->render(RenderByName, ctx);
    }
  }

  for (const auto &b : boids) {
    b->update(deltaTime);
    b->render(RenderByName, ctx);
  }
}

// because i dont want rmb.
void Tema2::CustomCameraUpdate(float deltaTime, int mods) {
  auto camera = GetSceneCamera();
  float speed = 20.0f * deltaTime;

  if (window->GetSpecialKeyState() & GLFW_MOD_SHIFT) {
    speed *= 2.0f;
  }

  glm::mat4 camWorld = glm::inverse(camera->GetViewMatrix());
  glm::vec3 right   =  glm::vec3(camWorld[0]);
  glm::vec3 up      =  glm::vec3(camWorld[1]);
  glm::vec3 forward = -glm::vec3(camWorld[2]);
  glm::vec3 pos     =  glm::vec3(camWorld[3]);

  if (window->KeyHold(GLFW_KEY_W)) pos += forward * speed;
  if (window->KeyHold(GLFW_KEY_S)) pos -= forward * speed;
  if (window->KeyHold(GLFW_KEY_D)) pos += right * speed;
  if (window->KeyHold(GLFW_KEY_A)) pos -= right * speed;
  if (window->KeyHold(GLFW_KEY_E)) pos += up * speed;
  if (window->KeyHold(GLFW_KEY_Q)) pos -= up * speed;

  camera->SetPosition(pos);
  camera->Update();
}

void Tema2::CustomCameraOnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
  auto camera = GetSceneCamera();
  camera->RotateOY(-(float)deltaX);
  camera->RotateOX(-(float)deltaY);
  camera->Update();
}

void Tema2::RenderHealthbar(const properties::RenderContext &ctx) {
  if (isSpectatorMode) return;

  float currentWidth = healthbar->getScale().x;
  float leftAnchorOffset = (entities::Healthbar::MAX_WIDTH - currentWidth) * 0.5f;

  // Local offset in camera space (-Z is forward in front of the lens)
  healthbar->setPosition(glm::vec3(-0.85f - leftAnchorOffset, 0.65f, -1.5f));

  properties::RenderContext hudCtx = ctx;
  hudCtx.parentMatrix = glm::inverse(GetSceneCamera()->GetViewMatrix());

  glDisable(GL_DEPTH_TEST);
  healthbar->render(RenderByName, hudCtx);
  glEnable(GL_DEPTH_TEST);
}
