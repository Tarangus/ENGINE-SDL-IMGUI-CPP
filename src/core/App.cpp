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
    return true;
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
    SDL_RenderPresent(app.renderer);
}

void ShutdownApp(App &app)
{
    ImGui_ImplSDLRenderer3_Shutdown(); // или ваш рендер-бэкенд
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext(ImGui::GetCurrentContext());

    SDL_DestroyRenderer(app.renderer);
    SDL_DestroyWindow(app.window);

    SDL_Quit();
}
void BeginFrame(App &app)
{
    SDL_SetRenderDrawColor(app.renderer, 24, 24, 28, 255);
    SDL_RenderClear(app.renderer);

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void EndFrame(App &app)
{
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), app.renderer);
    SetFps(app, 120);

    SDL_RenderPresent(app.renderer);
}
