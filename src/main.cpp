#include <core/App.hpp>
#include <editor/EditorUI.hpp>
#include <scene/Scene.hpp>

int main(int argc, char *argv[])
{
    App app;
    if (!InitApp(app, "Engine: Entity Editor", 1280, 720))
        return 1;
    while (app.running)
    {
        FpsLimitter(app, 120);
        ProcessEvents(app);
        BeginFrame(app);

        DrawEditorUI(app.registry, app);
        DrawFps(app);
        EndFrame(app);
    }

    ShutdownApp(app);
    return 0;
}
