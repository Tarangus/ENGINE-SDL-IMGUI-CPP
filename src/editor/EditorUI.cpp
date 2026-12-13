#include <editor/EditorUI.hpp>
#include <scene/Components.hpp>
#include <utils/Colors.hpp>

void DrawEntityNode(entt::registry &storage, entt::entity e)
{
    ImGui::Begin("ENTT");
    if (auto *name = storage.try_get<NameComponent>(e))
    {
        char buf[128];
        strncpy(buf, name->name.c_str(), sizeof(buf) - 1);
        buf[sizeof(buf) - 1] = 0;
        if (ImGui::InputText(name->name.c_str(), buf, sizeof(buf)))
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

void DrawHierarchyPanel(entt::registry &storage)
{
    ImGui::Begin("Entt Hirearchy Panel");
    ImGui::Separator();

    for (auto e : storage.view<NameComponent>())
    {
        if (storage.all_of<ParentComponent>(e))
            continue;
        DrawEntityNode(storage, e);
    }

    ImGui::End();
}

void DrawMenuHeader(App &app)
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

    if (ImGui::BeginPopupModal("Exit", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Close app without saving?");
        ImGui::Separator();

        if (ImGui::Selectable("Exit without saving"))
        {
            app.running = false;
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

void FpsLimitter(App &app, int target)
{
    const int TARGET_FPS  = target;
    const int FRAME_DELAY = 1000 / TARGET_FPS;

    Uint32 frameStart = SDL_GetTicks();

    int frameTime = SDL_GetTicks() - frameStart;
    if (frameTime < FRAME_DELAY)
    {
        SDL_Delay(FRAME_DELAY - frameTime);
    }
}

void DrawEditorUI(entt::registry &storage, App &app)
{
    DrawHierarchyPanel(storage);
    DrawMenuHeader(app);
}
