#include <core/App.hpp>
#include <editor/editor.hpp>
#include <scene/Scene.hpp>

int main(int argc, char *argv[])
{
    App app;
    if (!InitApp(app, "Entity Editor", 1280, 720))
        return 1;

    Scene activeScene;
    EditorEntityManager editor(activeScene);

    while (app.running)
    {
        UpdateTimer(app);
        ProcessEvents(app);

        activeScene.Update(app.timer.deltaTime);

        BeginFrame(app);
        activeScene.Render(app.renderer);
        CapFrameRate(app, 140.0f);
        EndFrame(app);
    }

    ShutdownApp(app);
    return 0;
}
