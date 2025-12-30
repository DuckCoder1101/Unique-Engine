#include <iostream>

#include <unique/core/application.h>
#include <unique/core/time.h>
#include <unique/core/window.h>
#include <unique/core/input.h>

#include <unique/graphics/renderer.h>

using namespace Unique::Graphics;
using namespace Unique::Core;

void Application::onStart() {}
void Application::onUpdate(double dt) {}
void Application::onShutdown() {}

void Application::run(const char *title, int width, int height)
{
  inputManager = std::make_unique<InputManager>();
  window = std::make_unique<Window>(title, width, height, inputManager.get());

  renderer = std::make_unique<Renderer>();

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

  onShutdown();
}
