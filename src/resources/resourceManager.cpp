#include <unique/resources/resourceManager.h>

using namespace Unique::Resources;

std::unordered_map<std::string, std::shared_ptr<Unique::Graphics::Mesh>> ResourceManager::meshes{};

void ResourceManager::shutdown()
{
  meshes.clear();
}

std::shared_ptr<Unique::Graphics::Mesh> ResourceManager::loadMesh(const std::string &key, const std::vector<glm::vec3> &vertices)
{
  auto exists = meshes.find(key);

  if (exists != meshes.end())
  {
    return exists->second;
  }

  auto mesh = std::make_shared<Mesh>(vertices);
  meshes[key] = mesh;

  return mesh;
}

std::shared_ptr<Unique::Graphics::Mesh> ResourceManager::getMesh(const std::string &key)
{
  auto mesh = meshes.find(key);

  if (mesh != meshes.end())
  {
    return mesh->second;
  }

  return nullptr;
}