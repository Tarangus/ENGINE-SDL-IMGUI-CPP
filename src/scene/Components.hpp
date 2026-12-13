#pragma once
#include "editor/EditorSystem.hpp"
#include <SDL3/SDL.h>
#include <string>
#include <vector>

struct TagComponent
{
    std::string name = "#";
};

struct TransformComponent
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct SpriteComponent
{
    float width    = 0.0f;
    float height   = 0.0f;
    float color[4] = {};
};

// Компоненты редактора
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
