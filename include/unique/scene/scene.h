#pragma once
#include <memory>
#include <vector>
#include <unordered_set>

namespace Unique::SceneSpace
{
  class GameObject;

  class Scene
  {
  public:
    void addObject(std::unique_ptr<GameObject> obj);
    void removeObject(int id);

    const std::vector<std::unique_ptr<GameObject>> &getObjects() const;

    void update(double dt);

  private:
    void flushPendingDestroyList();

  private:
    std::vector<std::unique_ptr<GameObject>> objects;
    std::unordered_set<int> pendingDestroy;
  };
}
