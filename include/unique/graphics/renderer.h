#pragma once

#include <vector>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

namespace Unique::SceneSpace
{
  class Scene;
  class Camera;
}

namespace Unique::Graphics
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

    Unique::SceneSpace::Scene *getScene() const
    {
      return scene;
    }

    Unique::SceneSpace::Camera *getCamera() const
    {
      return camera;
    }

    void setScene(Unique::SceneSpace::Scene *scene)
    {
      this->scene = scene;
    }

    void setCamera(Unique::SceneSpace::Camera *camera)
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
    Unique::SceneSpace::Camera *camera = nullptr;
    Unique::SceneSpace::Scene *scene = nullptr;

    GLuint shaderProgram;
    GLuint viewLoc, projLoc, modelLoc;
  };
}