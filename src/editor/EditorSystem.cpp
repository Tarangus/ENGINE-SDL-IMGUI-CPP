#include "scene/Components.hpp"
#include <cstdint>
#include <editor/EditorSystem.hpp>
#include <string>

static uint32_t entityRedactorID = 0;

void CreateEntity(entt::registry &storage)
{
    entityRedactorID++;
    auto e = storage.create();
    storage.emplace<NameComponent>(e, "<blank>" + std::to_string(entityRedactorID));
}

void DeleteEntity(entt::registry &storage, entt::entity &e) { storage.destroy(e); };

void SelectEntity(entt::entity e) {}
