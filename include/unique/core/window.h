#pragma once

struct GLFWwindow;

namespace Unique::Core
{
  class InputManager;

  class Window
  {
  public:
    Window(const char *title, int width, int height, InputManager *im) : width(width), height(height), title(title), inputManager(im)
    {
      create();
    }
    ~Window()
    {
      shutdown();
    }

    void pollEvents() const;
    void swapBuffers() const;
    bool shouldClose() const;

    void shutdown();

    GLFWwindow *getHandle();

    int getWidth() const
    {
      return width;
    }

    int getHeight() const
    {
      return height;
    }

  private:
    bool create();

    static void errorCallback(int code, const char *message);
    static void resizeCallback(GLFWwindow *win, int width, int height);
    static void keyCallback(GLFWwindow *win, int key, int scancode, int action, int mods);
    static void mouseCallback(GLFWwindow *win, double x, double y);

  private:
    GLFWwindow *window = nullptr;
    int width = 0, height = 0;
    const char *title;

    InputManager *inputManager;
  };
}
