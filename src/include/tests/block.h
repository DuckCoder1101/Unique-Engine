#include <components/render.h>
#include <scene/gameObject.h>
#include <resources/resourceManager.h>

namespace Engine::Graphics
{
  class Mesh;
}

using namespace Engine::Components;
using namespace Engine::Resources;
using namespace Engine::SceneSpace;

std::vector<glm::vec3> vertices = {
    // Face Frente (Z+)
    {-0.5f, -0.5f, 0.5f},
    {0.5f, -0.5f, 0.5f},
    {0.5f, 0.5f, 0.5f},
    {0.5f, 0.5f, 0.5f},
    {-0.5f, 0.5f, 0.5f},
    {-0.5f, -0.5f, 0.5f},

    // Face Trás (Z-)
    {-0.5f, -0.5f, -0.5f},
    {-0.5f, 0.5f, -0.5f},
    {0.5f, 0.5f, -0.5f},
    {0.5f, 0.5f, -0.5f},
    {0.5f, -0.5f, -0.5f},
    {-0.5f, -0.5f, -0.5f},

    // Face Esquerda (X-)
    {-0.5f, 0.5f, 0.5f},
    {-0.5f, 0.5f, -0.5f},
    {-0.5f, -0.5f, -0.5f},
    {-0.5f, -0.5f, -0.5f},
    {-0.5f, -0.5f, 0.5f},
    {-0.5f, 0.5f, 0.5f},

    // Face Direita (X+)
    {0.5f, 0.5f, 0.5f},
    {0.5f, -0.5f, -0.5f},
    {0.5f, 0.5f, -0.5f},
    {0.5f, -0.5f, -0.5f},
    {0.5f, 0.5f, 0.5f},
    {0.5f, -0.5f, 0.5f},

    // Face Cima (Y+)
    {-0.5f, 0.5f, -0.5f},
    {-0.5f, 0.5f, 0.5f},
    {0.5f, 0.5f, 0.5f},
    {0.5f, 0.5f, 0.5f},
    {0.5f, 0.5f, -0.5f},
    {-0.5f, 0.5f, -0.5f},

    // Face Baixo (Y-)
    {-0.5f, -0.5f, -0.5f},
    {0.5f, -0.5f, -0.5f},
    {0.5f, -0.5f, 0.5f},
    {0.5f, -0.5f, 0.5f},
    {-0.5f, -0.5f, 0.5f},
    {-0.5f, -0.5f, -0.5f}};

namespace Engine::Tests
{
  class Block : public GameObject
  {
  public:
    Block(glm::vec3 pos) : GameObject()
    {
      transform->setPosition(pos);

      // Render component
      auto render = std::make_unique<RenderComponent>(ResourceManager::loadMesh("Block", vertices));
      addComponent<RenderComponent>(std::move(render));
    };
    ~Block() override = default;

    void update(double dt) override {};
  };
}