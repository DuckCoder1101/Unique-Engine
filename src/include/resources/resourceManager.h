#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include <glm/glm.hpp>

#include <graphics/mesh.h>

using namespace Engine::Graphics;

namespace Engine::Resources
{
  class ResourceManager
  {
  public:
    static void shutdown();

    static std::shared_ptr<Engine::Graphics::Mesh> loadMesh(const std::string& key, const std::vector<glm::vec3>& vertices);
    static std::shared_ptr<Engine::Graphics::Mesh> getMesh(const std::string& key);

  private:
    static std::unordered_map<std::string, std::shared_ptr<Engine::Graphics::Mesh>> meshes;
  };
}