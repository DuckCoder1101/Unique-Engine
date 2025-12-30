#include <algorithm>

#include <unique/scene/gameObject.h>
#include <unique/scene/scene.h>

namespace Unique::SceneSpace
{
  void Scene::addObject(std::unique_ptr<GameObject> obj)
  {
    objects.push_back(std::move(obj));
  }

  void Scene::removeObject(int id)
  {
    pendingDestroy.insert(id);
  }

  const std::vector<std::unique_ptr<GameObject>> &Scene::getObjects() const
  {
    return objects;
  }

  void Scene::flushPendingDestroyList()
  {
    if (!pendingDestroy.empty())
    {
      std::erase_if(objects, [&](auto &obj)
                    { return pendingDestroy.contains(obj->getId()); });

      pendingDestroy.clear();
    }
  }

  void Scene::update(double dt)
  {
    for (auto &obj : objects)
    {
      if (obj->isActive())
        obj->update(dt);
    }

    flushPendingDestroyList();
  }
}
