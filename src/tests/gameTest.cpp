#include <memory>

#include <core/window.h>
#include <core/input.h>

#include <scene/scene.h>
#include <scene/camera.h>
#include <graphics/renderer.h>
#include <tests/gameTest.h>
#include <tests/block.h>

using namespace Engine::Core;
using namespace Engine::Graphics;
using namespace Engine::SceneSpace;
using namespace Engine::Tests;

#include <iostream>

void GameTest::onStart()
{
  camera = std::make_unique<Camera>(
      (float)window->getWidth() / (float)window->getHeight(),
      70.0f,
      0.5f,
      500.0f);

  currentScene = std::make_unique<Scene>();

  renderer->setCamera(camera.get());
  renderer->setScene(currentScene.get());

  auto block = std::make_unique<Block>(glm::vec3(0, 0, 0));
  currentScene->addObject(std::move(block));
}

void GameTest::onUpdate(double dt)
{
  // Câmera
  camera->rotate(inputManager->getMouseOffset());

  if (inputManager->isKeyDown(87))
  {
    camera->moveForward(dt);
  }

  else if (inputManager->isKeyDown(83))
  {
    camera->moveBakward(dt);
  }

  if (inputManager->isKeyDown(68))
  {
    camera->moveRight(dt);
  }

  else if (inputManager->isKeyDown(65))
  {
    camera->moveLeft(dt);
  }
}

void GameTest::onShutdown(){}