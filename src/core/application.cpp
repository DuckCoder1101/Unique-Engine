#include <iostream>

#include <core/application.h>
#include <core/time.h>
#include <core/window.h>
#include <core/input.h>

#include <graphics/renderer.h>

using namespace Engine::Graphics;
using namespace Engine::Core;

// Criação
Application::Application() {}

// Limpeza
Application::~Application()
{
  onShutdown();

  delete window;
}

void Application::onStart() {}
void Application::onUpdate(double dt) {}
void Application::onShutdown() {}

void Application::run()
{
  inputManager = new InputManager();
  window = new Window(800, 600, "Minha engine", inputManager);

  renderer = new Renderer();

  onStart();
  loop();
}

void Application::loop()
{
  while (!window->shouldClose())
  {
    double dt = Time::getDeltaTime();

    // Lógica de jogo
    onUpdate(dt);

    if (renderer)
    {
      renderer->beginFrame();
      renderer->draw();
      renderer->endFrame();
    }

    window->swapBuffers();
    window->pollEvents();
  }
}
