#include <iostream>
#include <algorithm>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <unique/components/transform.h>

using namespace Unique::Components;

void Transform::setParent(Transform *newParent)
{
  if (newParent == this)
  {
    std::cerr << "WARNING: Circular hierarchy prevented!" << std::endl;
    return;
  }

  if (parent)
  {
    auto &siblings = parent->children;
    siblings.erase(std::remove(siblings.begin(), siblings.end(), this),
                   siblings.end());
  }

  parent = newParent;

  if (parent)
  {
    parent->children.push_back(this);
  }
}

glm::mat4 Transform::getModelMatrix() const
{
  glm::mat4 model(1.0f);

  // Translação
  model = glm::translate(model, position);
  model *= glm::mat4_cast(rotation);
  model = glm::scale(model, scale);

  if (parent)
  {
    return parent->getModelMatrix() * model;
  }

  return model;
}