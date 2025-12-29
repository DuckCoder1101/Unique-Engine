#pragma once

#include <memory>

#include <components/component.h>
#include <components/transform.h>

namespace Engine::Graphics
{
  class Mesh;
  class Material;
}

namespace Engine::Components
{
  class RenderComponent : public Component
  {
  public:
    RenderComponent() {};
    RenderComponent(std::shared_ptr<Engine::Graphics::Mesh> mesh,
                    std::shared_ptr<Engine::Graphics::Material> material = nullptr) : mesh(mesh), material(material) {}

    virtual ~RenderComponent() = default;

    std::shared_ptr<Engine::Graphics::Mesh> getMesh() const
    {
      return mesh;
    }

    void setMesh(std::shared_ptr<Engine::Graphics::Mesh> m)
    {
      mesh = m;
    }

    std::shared_ptr<Engine::Graphics::Material> getMaterial() const
    {
      return material;
    }

    void setMaterial(std::shared_ptr<Engine::Graphics::Material> mat)
    {
      material = mat;
    }

    // lifecycle
    void onStart() override {}
    void onUpdate(double dt) override {}

  private:
    std::shared_ptr<Engine::Graphics::Mesh> mesh = nullptr;
    std::shared_ptr<Engine::Graphics::Material> material = nullptr;
  };
}
