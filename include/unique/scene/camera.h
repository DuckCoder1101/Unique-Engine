#pragma once

#include <glm/glm.hpp>
#include <unique/scene/gameObject.h>
#include <unique/components/transform.h>

using namespace Unique::Components;

namespace Unique::SceneSpace
{

  class Camera : public GameObject
  {
  public:
    Camera(float ar, float fov, float np, float fp);
    ~Camera() override = default;

    glm::mat4 getProjectionMatrix() const;
    glm::mat4 getViewMatrix() const;

    void rotate(glm::vec2 rotation);

    glm::vec3 getForward() const
    {
      return transform->getRotation() * glm::vec3(0, 0, -1);
    }

    glm::vec3 getRight() const
    {
      return transform->getRotation() * glm::vec3(1, 0, 0);
    }

    glm::vec3 getUp() const
    {
      return transform->getRotation() * glm::vec3(0, 1, 0);
    }

    // Aspect ratio
    void updateAspectRatio(int width, int height);

    // Movimento
    void moveForward(float delta);
    void moveBakward(float delta);
    void moveRight(float delta);
    void moveLeft(float delta);
    void moveUp(float delta);
    void moveDown(float delta);

  private:
    void update(double dt) override {};

  private:
    static constexpr float sensitivity = 0.1f;
    static constexpr float speed = 12;

    float fov;
    float aspectRatio;
    float nearPlane, farPlane;
  };
}