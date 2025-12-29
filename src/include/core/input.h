#pragma once

#include <glm/glm.hpp>
#include <unordered_map>

namespace Engine::Core
{
  class InputManager
  {
  public:
    bool isKeyDown(int keyCode) { return keyMap[keyCode]; }

    glm::vec2 getMouseOffset()
    {
      glm::vec2 offset = mouseOffset;
      mouseOffset = glm::vec2(0.0f);
      return offset;
    }

  private:
    friend class Window;

    void setKeyDown(int keyCode, bool isDown) { keyMap[keyCode] = isDown; }

    void setMousePosition(double xpos, double ypos)
    {
      if (firstMouse)
      {
        lastMousePosition = glm::vec2(xpos, ypos);
        firstMouse = false;
      }

      mouseOffset.x = xpos - lastMousePosition.x;
      mouseOffset.y = lastMousePosition.y - ypos;

      lastMousePosition = glm::vec2(xpos, ypos);
    }

  private:
    std::unordered_map<int, bool> keyMap;

    glm::vec2 lastMousePosition{0.0f};
    glm::vec2 mouseOffset{0.0f};
    bool firstMouse = true;
  };
}