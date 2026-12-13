#pragma once
#include "editor/EditorSystem.hpp"
#include <SDL3/SDL.h>
#include <string>

/**@brief struct using for process input events */
struct Input
{
    float mouseX      = 0.0f;
    float mouseY      = 0.0f;
    float mouseDeltaX = 0.0f;
    float mouseDeltaY = 0.0f;
    float wheelY      = 0.0f;

    bool leftDown     = false;
    bool leftClicked  = false;
    bool rightDown    = false;
    bool rightClicked = false;

    const bool *keys = nullptr;
    std::string textInput;

    bool IsKeyDown(SDL_Scancode key) const { return keys && keys[key]; }
};

/**@brief App wrapper, for init e.t.c */
struct App
{
    SDL_Window *window     = nullptr;
    SDL_Renderer *renderer = nullptr;
    Input input;
    bool running = true;
    entt::registry registry;
};

/**@brief Default app initialization */
bool InitApp(App &app, const char *title, int width, int height);

/**@brief Processing OS/User events. by SDL */
void ProcessEvents(App &app);

/**@brief Detalized output of tech information */
void RenderDebugOverlay(App &app);

/**@brief Wrapper of frame render */
void RenderFrame(App &app);

/**@brief Correct closing app */
void ShutdownApp(App &app);

/**@brief Wrapper of base start sequences */
void BeginFrame(App &app);

/**@brief Wrapper of base end sequences */
void EndFrame(App &app);

/**@brief Custom fps limitter */
void FpsLimitter(App &app, int target);

/**@brief Drawing fps info with avg frame time */
void DrawFps(App &app);
