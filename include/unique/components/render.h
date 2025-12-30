#pragma once

#include <memory>

#include <unique/components/component.h>
#include <unique/components/transform.h>

namespace Unique::Graphics
{
  class Mesh;
  class Material;
}

namespace Unique::Components
{
  class RenderComponent : public Component
  {
  public:
    RenderComponent() {};
    RenderComponent(std::shared_ptr<Unique::Graphics::Mesh> mesh,
                    std::shared_ptr<Unique::Graphics::Material> material = nullptr) : mesh(mesh), material(material) {}

    virtual ~RenderComponent() = default;

    std::shared_ptr<Unique::Graphics::Mesh> getMesh() const
    {
      return mesh;
    }

    void setMesh(std::shared_ptr<Unique::Graphics::Mesh> m)
    {
      mesh = m;
    }

    std::shared_ptr<Unique::Graphics::Material> getMaterial() const
    {
      return material;
    }

    void setMaterial(std::shared_ptr<Unique::Graphics::Material> mat)
    {
      material = mat;
    }

    // lifecycle
    void onStart() override {}
    void onUpdate(double dt) override {}

  private:
    std::shared_ptr<Unique::Graphics::Mesh> mesh = nullptr;
    std::shared_ptr<Unique::Graphics::Material> material = nullptr;
  };
}
