#pragma once

#include <entt.hpp>

void CreateEntity(entt::registry &storage);
void DeleteEntity(entt::registry &storage, entt::entity &e);
void SelectEntity(entt::entity e);
void ClearStorage(entt::registry &Storage);
