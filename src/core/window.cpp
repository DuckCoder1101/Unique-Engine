#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <core/input.h>
#include <core/window.h>

using namespace Engine::Core;

bool Window::create()
{
  if (!glfwInit())
  {
    std::cerr << "Failed to init GLFW\n";
    return false;
  }

  glfwSetErrorCallback(errorCallback);

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  window = glfwCreateWindow(width, height, title, nullptr, nullptr);

  if (!window)
  {
    std::cerr << "Failed to create window\n";
    glfwTerminate();
    return false;
  }

  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
  {
    std::cerr << "Failed to init GLAD\n";
    return false;
  }

  glfwSetWindowUserPointer(window, this);

  glfwSetWindowSizeCallback(window, resizeCallback);
  glfwSetKeyCallback(window, keyCallback);
  glfwSetCursorPosCallback(window, mouseCallback);

  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  return true;
}

void Window::errorCallback(int code, const char *message)
{
  std::cerr << "[GLFW ERROR] " << message << std::endl;
}

void Window::pollEvents() const
{
  glfwPollEvents();
}

void Window::swapBuffers() const
{
  glfwSwapBuffers(window);
}

bool Window::shouldClose() const
{
  return glfwWindowShouldClose(window);
}

void Window::shutdown()
{
  if (window)
  {
    glfwDestroyWindow(window);
  }

  glfwTerminate();
}

void Window::resizeCallback(GLFWwindow *win, int width, int height)
{
  auto *self = static_cast<Window *>(glfwGetWindowUserPointer(win));
  self->width = width;
  self->height = height;

  glViewport(0, 0, width, height);
}

void Window::keyCallback(GLFWwindow *win, int key, int scancode, int action, int mods)
{
  auto window = static_cast<Window *>(glfwGetWindowUserPointer(win));

  if (action == GLFW_PRESS)
  {
    window->inputManager->setKeyDown(key, true);
  }

  else if (action == GLFW_RELEASE)
  {
    window->inputManager->setKeyDown(key, false);
  }
}

void Window::mouseCallback(GLFWwindow *win, double x, double y)
{
  auto window = static_cast<Window *>(glfwGetWindowUserPointer(win));
  window->inputManager->setMousePosition(x, y);
}