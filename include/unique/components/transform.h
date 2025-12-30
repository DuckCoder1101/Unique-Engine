#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>

#include <unique/components/component.h>

namespace Unique::Components
{

  class Transform : public Component
  {
  public:
    Transform() : position(0), rotation(glm::quat(1, 0, 0, 0)), scale(1) {};
    Transform(const glm::vec3 &position, const glm::quat &rotation, const glm::vec3 &scale) : position(position), rotation(rotation), scale(scale) {};

    // Metodos do componente
    void onStart() override {};
    void onUpdate(double dt) override {};

    glm::vec3 getPosition() const
    {
      return position;
    }

    void setPosition(const glm::vec3 &position)
    {
      this->position = position;
    }

    glm::quat getRotation() const
    {
      return rotation;
    }

    void setRotation(const glm::quat &rotation)
    {
      this->rotation = rotation;
    }

    glm::vec3 getScale() const
    {
      return scale;
    }

    void setScale(const glm::vec3 &scale)
    {
      this->scale = scale;
    }

    Transform *getParent() const
    {
      return parent;
    }

    void setParent(Transform *parent);

    const std::vector<Transform *> getChildren() const
    {
      return children;
    }

    glm::mat4 getModelMatrix() const;

  private:
    glm::vec3 position, scale;
    glm::quat rotation;

    Transform *parent = nullptr;
    std::vector<Transform *> children;
  };
}