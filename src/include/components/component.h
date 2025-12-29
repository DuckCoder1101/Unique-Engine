#pragma once

namespace Engine::SceneSpace
{
  class GameObject;
}

namespace Engine::Components
{
  class Component
  {
  public:
    Engine::SceneSpace::GameObject *getGameObject()
    {
      return gameObject;
    }

    virtual ~Component() = default;

    virtual void onStart() = 0;
    virtual void onUpdate(double dt) = 0;

  protected:
  Engine::SceneSpace::GameObject *gameObject = nullptr;
  friend class Engine::SceneSpace::GameObject;
  };
}