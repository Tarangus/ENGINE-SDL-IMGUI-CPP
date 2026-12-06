#pragma once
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
    float accumTime = 0.0f;
    int frameCount = 0;
};

// И объявите функцию ограничения FPS:

struct App
{
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    Input input;
    Timer timer;
    bool running = true;
};

bool InitApp(App &app, const char *title, int width, int height);
void UpdateTimer(App &app);
void ProcessEvents(App &app);
void RenderDebugOverlay(App &app);
void RenderFrame(App &app);
void ShutdownApp(App &app);
void BeginFrame(App &app);
void EndFrame(App &app);
void CapFrameRate(App &app, float targetFps);
