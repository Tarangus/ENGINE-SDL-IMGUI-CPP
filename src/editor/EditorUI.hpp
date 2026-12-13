#pragma once

#include "core/App.hpp"
#include "editor/EditorSystem.hpp"
#include <imgui.h>

/**@brief This func drawing all things of UI */
void DrawEditorUI(entt::registry &storage, App &app);

/**@brief This func drawing a single entt node */
void DrawEntityNode(entt::entity e);

/**@brief This func drawing a hierarchy panel,
 *to show entities and relations between */
void DrawHierarchyPanel(entt::registry &storage);

/**@brief This func drawing header menu */
void DrawMenuHeader(App &app);
