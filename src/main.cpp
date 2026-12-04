#include "system.h"

int main(int argc, char *argv[])
{
    App app;
    if (!InitApp(app, "SDL3 App", 1280, 720))
    {
        return 1;
    }

    while (app.running)
    {
        ProcessEvents(app);
        RenderFrame(app);
    }

    ShutdownApp(app);
    return 0;
}
