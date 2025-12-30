#pragma once

#include <memory>
#include <glm/glm.hpp>

#include <unique/components/transform.h>

using namespace Unique::Components;

namespace Unique::SceneSpace
{
  class GameObject
  {
  public:
    GameObject() : id(GameObject::nextId++), active(true)
    {
      auto t = std::make_unique<Transform>();
      this->transform = t.get();
      addComponent<Transform>(std::move(t));
    };

    virtual ~GameObject() = default;
    virtual void update(const double dt) = 0;

    int getId() const
    {
      return id;
    }

    bool isActive() const
    {
      return active;
    }

    void setActive(const bool active)
    {
      this->active = active;
    }

    Transform &getTransform()
    {
      return *transform;
    }

    const Transform &getTransform() const
    {
      return *transform;
    }

    // Componentes
    template <typename T, typename... Args>
    T *addComponent(std::unique_ptr<T> component)
    {
      static_assert(std::is_base_of_v<Component, T>, "T precisa herdar componente!");
      component->gameObject = this;

      T *ptr = component.get();
      components.push_back(std::move(component));

      ptr->onStart();
      return ptr;
    }

    template <typename T>
    T *getComponent() const
    {
      for (auto &c : components)
      {
        if (auto comp = dynamic_cast<T *>(c.get()))
        {
          return comp;
        }
      }

      return nullptr;
    }

  protected:
    const int id;
    static int nextId;

    bool active;

    // Componentes
    std::vector<std::unique_ptr<Component>> components;
    Transform *transform = nullptr;
  };
}