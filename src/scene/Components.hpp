#pragma once
#include <SDL3/SDL.h>
#include <scene/Scene.hpp>
#include <string>

struct TagComponent
{
    std::string name = "New Entity";
};

struct TransformComponent
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct SpriteComponent
{
    float width = 50.0f;
    float height = 50.0f;
    float color[4] = {0.31f, 0.55f, 1.0f, 1.0f}; // R, G, B, A (0..1)
};

// Компоненты, которые редактор ожидает у "нормальной" сущности
struct NameComponent
{
    std::string name = "Entity";
};
struct Transform
{
    float x = 0, y = 0, z = 0;
};
struct ParentComponent
{
    entt::entity parent = entt::null;
};
struct ChildrenComponent
{
    std::vector<entt::entity> children;
};
