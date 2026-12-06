#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <core/App.hpp>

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

    const char *videoDriver = SDL_GetCurrentVideoDriver();
    SDL_Log("Video driver: %s", videoDriver ? videoDriver : "NULL");
    if (!videoDriver)
    {
        return false;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForSDLRenderer(app.window, app.renderer);
    ImGui_ImplSDLRenderer3_Init(app.renderer);

    // ... остальная инициализация ...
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
        ImGui_ImplSDL3_ProcessEvent(&event);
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
void BeginFrame(App &app)
{
    // 1. Очищаем фон окна SDL
    SDL_SetRenderDrawColor(app.renderer, 24, 24, 28, 255);
    SDL_RenderClear(app.renderer);

    // 2. Открываем новый кадр ImGui
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void EndFrame(App &app)
{
    // 3. Собираем и рисуем весь накопленный UI (окна Editor и т.д.)
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app.renderer);

    // 4. Выводим дебаг-оверлей (FPS) и показываем кадр на мониторе
    RenderDebugOverlay(app);
    SDL_RenderPresent(app.renderer);
}

void CapFrameRate(App &app, float targetFps)
{
    if (targetFps <= 0)
        return;

    // Считаем, сколько времени прошло с начала текущего кадра (в секундах)
    Uint64 now = SDL_GetPerformanceCounter();
    double elapsedSec =
        static_cast<double>(now - app.timer.lastCounter) / static_cast<double>(app.timer.frequency);
    double targetSec = 1.0 / static_cast<double>(targetFps);

    // Если кадр отрисовался быстрее лимита — усыпляем поток ровно на остаток времени (в
    // наносекундах)
    if (elapsedSec < targetSec)
    {
        Uint64 sleepNs = static_cast<Uint64>((targetSec - elapsedSec) * 1'000'000'000.0);
        SDL_DelayPrecise(sleepNs);
    }
}
