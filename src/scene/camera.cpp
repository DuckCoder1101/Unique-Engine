#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <unique/scene/camera.h>
#include <unique/scene/gameObject.h>

using namespace Unique::SceneSpace;
using namespace Unique::Components;

Camera::Camera(float ar, float fov, float np, float fp) : GameObject()
{
  aspectRatio = ar;
  this->fov = fov;
  nearPlane = np;
  farPlane = fp;

  transform->setPosition({0, 0, 3});
  transform->setRotation({1, 0, 0, 0});
  transform->setScale({1, 1, 1});
}

void Camera::rotate(glm::vec2 offset)
{
  offset.x = glm::radians(-offset.x * sensitivity);
  offset.y = glm::radians(offset.y * sensitivity);

  auto yawQuat = glm::angleAxis(offset.x, glm::vec3(0, 1, 0));
  auto pitchQuat = glm::angleAxis(offset.y, glm::vec3(1, 0, 0));

  auto rot = yawQuat * transform->getRotation() * pitchQuat;
  transform->setRotation(glm::normalize(rot));
}

// Atualiza o aspect ratio
void Camera::updateAspectRatio(int width, int height)
{
  aspectRatio = (float)width / (float)height;
}

// View matrix
glm::mat4 Camera::getViewMatrix() const
{
  return glm::inverse(transform->getModelMatrix());
}

// Projection matrix
glm::mat4 Camera::getProjectionMatrix() const
{
  return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

// Movimento
void Camera::moveForward(float delta)
{
  transform->setPosition(transform->getPosition() + getForward() * speed * delta);
}

void Camera::moveBakward(float delta)
{
  transform->setPosition(transform->getPosition() - getForward() * speed * delta);
}

void Camera::moveRight(float delta)
{
  transform->setPosition(transform->getPosition() + getRight() * speed * delta);
}

void Camera::moveLeft(float delta)
{
  transform->setPosition(transform->getPosition() - getRight() * speed * delta);
}

void Camera::moveUp(float delta)
{
  transform->setPosition(transform->getPosition() + getUp() * speed * delta);
}

void Camera::moveDown(float delta)
{
  transform->setPosition(transform->getPosition() - getUp() * speed * delta);
}