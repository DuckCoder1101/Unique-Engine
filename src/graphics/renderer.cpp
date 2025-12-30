#include <iostream>
#include <fstream>
#include <string>

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <unique/scene/camera.h>
#include <unique/scene/scene.h>

#include <unique/graphics/mesh.h>

#include <unique/components/render.h>

#include <unique/graphics/renderer.h>

using namespace Unique::Graphics;
using namespace Unique::Components;

GLuint Renderer::loadShaderFromFile(const char *filePath, GLenum shaderType)
{
  // Lê o código-fonte do shader a partir do arquivo
  std::string shaderCode;
  std::ifstream shaderFile(filePath, std::ios::in);

  if (!shaderFile.is_open())
  {
    std::cerr << "Não foi possível abrir o arquivo de shader: " << filePath << std::endl;
    return 0;
  }

  // Lê o arquivo linha por linha
  std::string line;
  while (std::getline(shaderFile, line))
  {
    shaderCode += line + "\n";
  }

  shaderFile.close();

  const char *source = shaderCode.c_str();

  // Cria o shader
  GLuint shader = glCreateShader(shaderType);
  glShaderSource(shader, 1, &source, nullptr);

  // Compila o shader
  if (!compileShader(shader))
  {
    return 0;
  }

  return shader;
}

bool Renderer::compileShader(GLuint shader)
{
  glCompileShader(shader);

  // Verificação de erros de compilação
  GLint success;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

  if (!success)
  {
    char infoLog[512];
    glGetShaderInfoLog(shader, 512, nullptr, infoLog);

    std::cerr << "Erro de compilação do shader: " << infoLog << std::endl;
    glDeleteShader(shader);
  }

  return success;
}

void Renderer::createShaderProgram(GLuint vertexShader, GLuint fragmentShader)
{
  shaderProgram = glCreateProgram();

  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);

  glLinkProgram(shaderProgram);

  // Verificação de erros de linkagem
  GLint success;
  glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

  if (!success)
  {
    char infoLog[512];
    glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
    std::cerr << "Erro de linkagem do programa: " << infoLog << std::endl;
    return;
  }

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
}

void Renderer::initialize()
{
  // Configurações iniciais do OpenGL
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LESS);

  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  glFrontFace(GL_CCW);

  // Compila os shaders
  auto vertexShader = loadShaderFromFile("assets/shaders/basic.vert", GL_VERTEX_SHADER);
  auto fragmentShader = loadShaderFromFile("assets/shaders/basic.frag", GL_FRAGMENT_SHADER);

  if (vertexShader == 0 || fragmentShader == 0)
  {
    std::cerr << "Falha ao compilar os shaders." << std::endl;
    return;
  }

  // Cria o programa de shaders
  createShaderProgram(vertexShader, fragmentShader);

  // View, projection e model
  viewLoc = glGetUniformLocation(shaderProgram, "view");
  projLoc = glGetUniformLocation(shaderProgram, "projection");
  modelLoc = glGetUniformLocation(shaderProgram, "model");
}

void Renderer::render() const
{
  for (auto &obj : scene->getObjects())
  {
    if (obj->isActive())
    {
      if (auto renderComp = obj->getComponent<RenderComponent>())
      {

        auto model = obj->getTransform().getModelMatrix();
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        auto mesh = renderComp->getMesh();

        mesh->bind();
        glDrawArrays(GL_TRIANGLES, 0, mesh->getVertexCount());

      }
    }
  }
}

void Renderer::beginFrame() const
{
  // Limpa a tela no início de cada frame

  glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::draw() const
{
  if (camera == nullptr || scene == nullptr || shaderProgram == 0)
  {
    return;
  }

  glUseProgram(shaderProgram);

  // Renderiza a câmera
  glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(camera->getViewMatrix()));
  glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(camera->getProjectionMatrix()));

  // Renderiza os objetos
  render();
}

void Renderer::endFrame() const
{
  // Operações necessárias no final do frame
  glUseProgram(0);
}

void Renderer::shutdown()
{
  // Limpeza dos recursos alocados
  if (shaderProgram != 0)
  {
    glDeleteProgram(shaderProgram);
    shaderProgram = 0;
  }
}