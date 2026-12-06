#pragma once
#include <entt.hpp>

struct SDL_Renderer;

class Scene
{
  public:
    entt::entity CreateEntity(const std::string &name = "New Entity");
    void DestroyEntity(entt::entity entity);

    void Update(float dt);
    void Render(SDL_Renderer *renderer);

    // Доступ к единственному хранилищу
    entt::registry &Registry() { return m_registry; }

  private:
    entt::registry m_registry; // <-- Единственный экземпляр в программе!
};
