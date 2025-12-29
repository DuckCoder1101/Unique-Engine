#include <memory>

#include <core/application.h>
#include <scene/scene.h>
#include <scene/camera.h>

namespace Engine::Graphics
{
  class Renderer;
}

namespace Engine::Tests
{
  class GameTest : public Engine::Core::Application
  {
  public:
    ~GameTest() override = default;

    void onStart() override;
    void onUpdate(double dt) override;
    void onShutdown() override;

  private:
    std::unique_ptr<Engine::SceneSpace::Scene> currentScene = nullptr;
    std::unique_ptr<Engine::SceneSpace::Camera> camera = nullptr;
  };
}