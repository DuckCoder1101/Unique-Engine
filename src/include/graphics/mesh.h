#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

namespace Engine::Graphics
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