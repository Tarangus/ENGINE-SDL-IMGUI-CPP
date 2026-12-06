#include <SDL3/SDL.h>
#include <string>

struct Input
{
    float mouseX = 0.0f;
    float mouseY = 0.0f;
    float mouseDeltaX = 0.0f;
    float mouseDeltaY = 0.0f;
    float wheelY = 0.0f;

    bool leftDown = false;
    bool leftClicked = false;
    bool rightDown = false;
    bool rightClicked = false;

    const bool *keys = nullptr;
    std::string textInput;

    bool IsKeyDown(SDL_Scancode key) const { return keys && keys[key]; }
};

struct Timer
{
    Uint64 lastCounter = 0;
    Uint64 frequency = 0;
    float deltaTime = 0.0f;
    float fps = 0.0f;
    float frameTimeMs = 0.0f;

    // Вспомогательные поля для плавного усреднения FPS
    float accumTime = 0.0f;
    int frameCount = 0;
};

struct App
{
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    Input input;
    Timer timer;
    bool running = true;
};

bool InitApp(App &app, const char *title, int width, int height)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(title, width, height, SDL_WINDOW_RESIZABLE, &app.window,
                                     &app.renderer))
    {
        SDL_Log("Window/Renderer creation failed: %s", SDL_GetError());
        return false;
    }

    SDL_SetRenderVSync(app.renderer, 0);
    app.input.keys = SDL_GetKeyboardState(nullptr);

    // Инициализация таймера
    app.timer.frequency = SDL_GetPerformanceFrequency();
    app.timer.lastCounter = SDL_GetPerformanceCounter();
    return true;
}

void UpdateTimer(App &app)
{
    Timer &t = app.timer;
    Uint64 now = SDL_GetPerformanceCounter();

    t.deltaTime = static_cast<float>(now - t.lastCounter) / static_cast<float>(t.frequency);
    t.lastCounter = now;

    // Защита от скачков deltaTime при перетаскивании окна
    if (t.deltaTime > 0.1f)
    {
        t.deltaTime = 0.1f;
    }

    // Усредняем показатели каждые 0.25 секунды для читаемости
    t.accumTime += t.deltaTime;
    t.frameCount++;
    if (t.accumTime >= 0.25f)
    {
        t.fps = static_cast<float>(t.frameCount) / t.accumTime;
        t.frameTimeMs = (t.accumTime / static_cast<float>(t.frameCount)) * 1000.0f;
        t.accumTime = 0.0f;
        t.frameCount = 0;
    }
}

void ProcessEvents(App &app)
{
    Input &in = app.input;

    in.leftClicked = false;
    in.rightClicked = false;
    in.mouseDeltaX = 0.0f;
    in.mouseDeltaY = 0.0f;
    in.wheelY = 0.0f;
    in.textInput.clear();

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_EVENT_QUIT:
            app.running = false;
            break;
        case SDL_EVENT_MOUSE_MOTION:
            in.mouseDeltaX += event.motion.xrel;
            in.mouseDeltaY += event.motion.yrel;
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            in.wheelY += event.wheel.y;
            break;
        case SDL_EVENT_TEXT_INPUT:
            in.textInput += event.text.text;
            break;
        case SDL_EVENT_KEY_DOWN:
            if (!event.key.repeat && event.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                app.running = false;
            }
            break;
        }
    }

    SDL_MouseButtonFlags buttons = SDL_GetMouseState(&in.mouseX, &in.mouseY);

    bool leftNow = (buttons & SDL_BUTTON_LMASK) != 0;
    in.leftClicked = (leftNow && !in.leftDown);
    in.leftDown = leftNow;

    bool rightNow = (buttons & SDL_BUTTON_RMASK) != 0;
    in.rightClicked = (rightNow && !in.rightDown);
    in.rightDown = rightNow;
}

void RenderDebugOverlay(App &app)
{
    SDL_SetRenderScale(app.renderer, 2.0f, 2.0f);
    SDL_SetRenderDrawColor(app.renderer, 100, 255, 140, 255);
    SDL_RenderDebugTextFormat(app.renderer, 10.0f, 10.0f, "FPS: %.0f (%.2f ms)", app.timer.fps,
                              app.timer.frameTimeMs);
    SDL_SetRenderScale(app.renderer, 1.0f, 1.0f);
}

void RenderFrame(App &app)
{
    SDL_SetRenderDrawColor(app.renderer, 24, 24, 28, 255);
    SDL_RenderClear(app.renderer);

    // Здесь рисуется основной интерфейс / игра (доступно app.timer.deltaTime)

    RenderDebugOverlay(app);
    SDL_RenderPresent(app.renderer);
}

void ShutdownApp(App &app)
{
    SDL_DestroyRenderer(app.renderer);
    SDL_DestroyWindow(app.window);
    SDL_Quit();
}

int main(int argc, char *argv[])
{
    App app;
    if (!InitApp(app, "SDL3 App", 1280, 720))
    {
        return 1;
    }

    while (app.running)
    {
        UpdateTimer(app);
        ProcessEvents(app);
        RenderFrame(app);
    }

    ShutdownApp(app);
    return 0;
}
