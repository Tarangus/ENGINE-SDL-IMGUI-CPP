#include <SDL3/SDL.h>
#include <string>

struct Input
{
    // Мышь
    float mouseX = 0.0f;
    float mouseY = 0.0f;
    float mouseDeltaX = 0.0f;
    float mouseDeltaY = 0.0f;
    float wheelY = 0.0f;

    bool leftDown = false;     // Удерживается ЛКМ
    bool leftClicked = false;  // Нажата ЛКМ в этом кадре
    bool rightDown = false;    // Удерживается ПКМ
    bool rightClicked = false; // Нажата ПКМ в этом кадре

    // Клавиатура
    const bool *keys = nullptr; // Массив зажатых клавиш (SDL_SCANCODE_*)
    std::string textInput;      // Введенные за кадр символы (UTF-8)

    bool IsKeyDown(SDL_Scancode key) const { return keys && keys[key]; }
};

struct App
{
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    Input input;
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
    app.input.keys = SDL_GetKeyboardState(nullptr); // Указатель валиден все время работы SDL
    return true;
}

void ProcessEvents(App &app)
{
    Input &in = app.input;

    // 1. Сбрасываем однокадровые события
    in.leftClicked = false;
    in.rightClicked = false;
    in.mouseDeltaX = 0.0f;
    in.mouseDeltaY = 0.0f;
    in.wheelY = 0.0f;

    // 2. Разбираем очередь событий SDL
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

        case SDL_EVENT_KEY_DOWN:
            if (!event.key.repeat && event.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                app.running = false; // Выход по Esc для удобства
            }
            break;
        }
    }

    // 3. Читаем актуальное состояние мыши в конце опроса (минимальный инпут-лаг)
    SDL_MouseButtonFlags buttons = SDL_GetMouseState(&in.mouseX, &in.mouseY);

    bool leftNow = (buttons & SDL_BUTTON_LMASK) != 0;
    in.leftClicked = (leftNow && !in.leftDown);
    in.leftDown = leftNow;

    bool rightNow = (buttons & SDL_BUTTON_RMASK) != 0;
    in.rightClicked = (rightNow && !in.rightDown);
    in.rightDown = rightNow;
}

void RenderFrame(App &app)
{
    SDL_SetRenderDrawColor(app.renderer, 24, 24, 28, 255);
    SDL_RenderClear(app.renderer);

    // Пример использования Input:
    if (app.input.leftClicked)
    {
        SDL_Log("Click at: %.0f, %.0f", app.input.mouseX, app.input.mouseY);
    }
    if (app.input.IsKeyDown(SDL_SCANCODE_SPACE))
    {
        SDL_SetRenderDrawColor(app.renderer, 80, 140, 255, 255);
        SDL_FRect box = {app.input.mouseX - 25.0f, app.input.mouseY - 25.0f, 50.0f, 50.0f};
        SDL_RenderFillRect(app.renderer, &box);
    }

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
        ProcessEvents(app);
        RenderFrame(app);
    }

    ShutdownApp(app);
    return 0;
}
