#include "editor/EditorSystem.hpp"
#include "editor/EditorUI.hpp"
#include <core/App.hpp>
#include <scene/Scene.hpp>

int main(int argc, char *argv[])
{
    App app;
    if (!InitApp(app, "Engine: Entity Editor", 1280, 720))
        return 1;
    while (app.running)
    {

        ProcessEvents(app);
        BeginFrame(app);
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                    1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
        DrawEditorUI(enttStorage, app);

        EndFrame(app);
    }

    ShutdownApp(app);
    return 0;
}
