#include <SDL3/SDL.h>
#include <scene/Components.hpp>
#include <scene/Scene.hpp>

void Scene::Update(float dt)
{
    // Здесь позже появятся системы физики, движения, анимаций и логики
    (void)dt;
}

void Scene::Render(SDL_Renderer *renderer)
{
    auto view = m_registry.view<Transform, SpriteComponent>();
    for (auto [entity, transform, sprite] : view.each())
    {
        SDL_SetRenderDrawColorFloat(renderer, sprite.color[0], sprite.color[1], sprite.color[2],
                                    sprite.color[3]);
        SDL_FRect rect = {transform.x, transform.y, sprite.width, sprite.height};
        SDL_RenderFillRect(renderer, &rect);
    }
}
