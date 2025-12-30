#include <unique/graphics/mesh.h>

using namespace Unique::Graphics;

Mesh::Mesh(std::vector<glm::vec3> vertices) : VAO(0), VBO(0)
{
  vertexCount = vertices.size();

  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);

  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER,
               vertices.size() * sizeof(glm::vec3),
               vertices.data(),
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void *)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);
};

Mesh::~Mesh()
{
  if (VBO)
  {
    glDeleteBuffers(1, &VBO);
  }

  if (VAO)
  {
    glDeleteVertexArrays(1, &VAO);
  }
}

void Mesh::bind() const
{
  glBindVertexArray(VAO);
}