#pragma once

#include <vector>
#include <glad/glad.h>

namespace Engine::SceneSpace
{
  class Scene;
  class Camera;
}

namespace Engine::Graphics
{
  class Renderer
  {
  public:
    Renderer()
    {
      initialize();
    }

    ~Renderer()
    {
      shutdown();
    }

    Engine::SceneSpace::Scene *getScene() const
    {
      return scene;
    }

    Engine::SceneSpace::Camera *getCamera() const
    {
      return camera;
    }

    void setScene(Engine::SceneSpace::Scene *scene)
    {
      this->scene = scene;
    }

    void setCamera(Engine::SceneSpace::Camera *camera)
    {
      this->camera = camera;
    }

    void beginFrame() const;
    void draw() const;
    void endFrame() const;

  private:
    GLuint loadShaderFromFile(const char *filePath, GLenum shaderType);
    bool compileShader(GLuint shader);
    void createShaderProgram(GLuint vertexShader, GLuint fragmentShader);

    void render() const;

    void initialize();
    void shutdown();

  private:
    Engine::SceneSpace::Camera *camera = nullptr;
    Engine::SceneSpace::Scene *scene = nullptr;

    GLuint shaderProgram;
    GLuint viewLoc, projLoc, modelLoc;
  };
}