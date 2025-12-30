#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>

namespace Unique::Graphics
{
  class Mesh
  {
  public:
    Mesh(const Mesh &) = delete;
    Mesh &operator=(const Mesh &) = delete;

    Mesh(std::vector<glm::vec3> vertices);
    ~Mesh();

    void bind() const;

    int getVertexCount() const
    {
      return vertexCount;
    }

  private:
    GLuint VAO, VBO;
    int vertexCount;
  };
}