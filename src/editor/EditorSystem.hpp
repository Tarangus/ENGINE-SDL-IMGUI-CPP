#pragma once

#include <entt.hpp>

static entt::registry enttStorage; // Global entt storage for entt editor and engine

void CreateEntity(entt::registry &storage);
void DeleteEntity(entt::registry &storage, entt::entity &e);
