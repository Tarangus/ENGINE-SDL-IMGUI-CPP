#include "editor/EditorSystem.hpp"
#include "imgui.h"
#include "scene/Components.hpp"
#include <editor/EditorUI.hpp>

void DrawHierarchyPanel(entt::registry &storage)
{
    ImGui::Begin("Entt Hirearchy Panel");

    if (ImGui::Button("Create new thing"))
    {
        CreateEntity(enttStorage);
    }
    ImGui::Separator();

    for (auto e : enttStorage.view<NameComponent>())
    {
        if (enttStorage.all_of<ParentComponent>(e))
            continue;
        DrawEntityNode(e);
    }

    ImGui::End();
}

void DrawEntityNode(entt::entity e)
{
    ImGui::Begin("ENTT");
    if (auto *name = enttStorage.try_get<NameComponent>(e))
    {
        char buf[128];
        strncpy(buf, name->name.c_str(), sizeof(buf) - 1);
        buf[sizeof(buf) - 1] = 0;
        if (ImGui::InputText("#", buf, sizeof(buf)))
        {
            name->name = buf;
        }
    }
    if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(0) && !ImGui::IsAnyItemHovered())
    {
        // Select(entt::null);
    }
    ImGui::Separator();

    ImGui::End();
}

void DrawMenuHeader(App app)
{
    ImGuiID popup_id = ImGui::GetID("Exit");

    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("Main"))
        {
            if (ImGui::MenuItem("Exit"))
            {
                ImGui::OpenPopup(popup_id); // ID-стек: MainMenuBar > Main > Exit
            }

            if (ImGui::BeginMenu("UI Settings"))
            {
                if (ImGui::MenuItem("UI Text size"))
                {
                    ImGuiStyle &style = ImGui::GetStyle();
                }
                ImGui::EndMenu();
            }

            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }

    // Открываем модальное окно в том же стеке ID, что и OpenPopup
    // (оба на верхнем уровне функции DrawMenuHeader)
    if (ImGui::BeginPopupModal("Exit", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Close app without saving?");
        ImGui::Separator();

        if (ImGui::Selectable("Exit without saving"))
        {
            ImGui::CloseCurrentPopup();
            ShutdownApp(app);
        }

        if (ImGui::Selectable("Save and Exit"))
        {
            ImGui::CloseCurrentPopup();
        }

        if (ImGui::Selectable("Decline exit"))
        {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}

void SetFps(App app, int target)
{
    const int TARGET_FPS = target;
    const int FRAME_DELAY = 1000 / TARGET_FPS;

    Uint32 frameStart = SDL_GetTicks();

    int frameTime = SDL_GetTicks() - frameStart;
    if (frameTime < FRAME_DELAY)
    {
        SDL_Delay(FRAME_DELAY - frameTime);
    }
}

void DrawEditorUI(entt::registry &storage, App app)
{
    DrawHierarchyPanel(storage);
    DrawMenuHeader(app);
}
