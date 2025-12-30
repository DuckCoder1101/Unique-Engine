#pragma once

namespace Unique::SceneSpace
{
  class GameObject;
}

namespace Unique::Components
{
  class Component
  {
  public:
    Unique::SceneSpace::GameObject *getGameObject()
    {
      return gameObject;
    }

    virtual ~Component() = default;

    virtual void onStart() = 0;
    virtual void onUpdate(double dt) = 0;

  protected:
    Unique::SceneSpace::GameObject *gameObject = nullptr;
    friend class Unique::SceneSpace::GameObject;
  };
}