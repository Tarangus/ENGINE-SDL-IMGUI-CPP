#define CLAY_IMPLEMENTATION
#include "clay.h"
#include <SDL3/SDL.h>
#include <cstdio>
#include <cstdlib>

void HandleClayErrors(Clay_ErrorData errorData) {
    printf("Clay Error: %s\n", errorData.errorText.chars);
}

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("SDL_Init error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    // Автоматически выберет Direct3D 11, OpenGL или Software fallback
    if (!SDL_CreateWindowAndRenderer("Clay + SDL3 Renderer", 1280, 720, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        printf("CreateWindowAndRenderer error: %s\n", SDL_GetError());
        return 1;
    }

    // Отключаем V-Sync для минимального инпут-лага (или поставьте 1 для плавности)
    SDL_SetRenderVSync(renderer, 0);

    printf("Active Renderer: %s\n", SDL_GetRendererName(renderer));

    // Инициализация Clay
    uint64_t totalMemorySize = Clay_MinMemorySize();
    Clay_Arena arena = Clay_CreateArenaWithCapacityAndMemory(totalMemorySize, malloc(totalMemorySize));
    Clay_Initialize(arena, { 1280.0f, 720.0f }, { HandleClayErrors });

    bool running = true;
    // Перед циклом while (running):
    Uint64 lastCounter = SDL_GetPerformanceCounter();
    Uint64 perfFreq = SDL_GetPerformanceFrequency();
    float fps = 0.0f;
    float frameTimeMs = 0.0f;
    float updateTimer = 0.0f;
    int frameCount = 0;

    while (running)
    {
        SDL_SetRenderDrawColor(renderer, 24, 24, 28, 255);
        SDL_RenderClear(renderer);
        Uint64 currentCounter = SDL_GetPerformanceCounter();
        float deltaTime = (float)(currentCounter - lastCounter) / (float)perfFreq;
        lastCounter = currentCounter;

        updateTimer += deltaTime;
            frameCount++;
            if (updateTimer >= 0.25f) {
                fps = (float)frameCount / updateTimer;
                frameTimeMs = (updateTimer / (float)frameCount) * 1000.0f;
                updateTimer = 0.0f;
                frameCount = 0;
            }

        SDL_Event event;
        float mouseX, mouseY;
        uint32_t mouseState = SDL_GetMouseState(&mouseX, &mouseY);

        while (SDL_WaitEventTimeout(&event, 16)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_WINDOW_RESIZED) {
                Clay_SetLayoutDimensions({ (float)event.window.data1, (float)event.window.data2 });
            }
        }
        Clay_SetPointerState({ mouseX, mouseY }, (mouseState & SDL_BUTTON_LMASK) != 0);

        // 1. Верстка интерфейса (Flexbox)
        Clay_BeginLayout();
        CLAY(CLAY_ID("Root"), {
            .layout = {
                .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
                .padding = CLAY_PADDING_ALL(24),
                .childAlignment = { CLAY_ALIGN_X_CENTER, CLAY_ALIGN_Y_CENTER }
            },
            .backgroundColor = { 24, 24, 28, 255 }
        }) {
            CLAY(CLAY_ID("Button"), {
                .layout = { .sizing = { CLAY_SIZING_FIXED(240), CLAY_SIZING_FIXED(60) } },
                .backgroundColor = Clay_Hovered() ? Clay_Color{ 80, 140, 255, 255 } : Clay_Color{ 50, 50, 60, 255 },
                .cornerRadius = CLAY_CORNER_RADIUS(12)
            }) {}
            SDL_SetRenderScale(renderer, 2.0f, 2.0f); // Увеличиваем масштаб шрифта в 2 раза для читаемости
                SDL_SetRenderDrawColor(renderer, 100, 255, 140, 255); // Ярко-зеленый цвет текста
                SDL_RenderDebugTextFormat(renderer, 10.0f, 10.0f, "FPS: %.0f (%.2f ms)", fps, frameTimeMs);
                SDL_SetRenderScale(renderer, 1.0f, 1.0f); // Возвращаем масштаб обратно в 1.0

                SDL_RenderPresent(renderer);
        }
        Clay_RenderCommandArray commands = Clay_EndLayout(deltaTime);

        SDL_SetRenderDrawColor(renderer, 24, 24, 28, 255);
        SDL_RenderClear(renderer);

        // 2. Отрисовка команд Clay через SDL_Renderer

        for (int32_t i = 0; i < commands.length; i++) {
            Clay_RenderCommand* cmd = Clay_RenderCommandArray_Get(&commands, i);
            if (cmd->commandType == CLAY_RENDER_COMMAND_TYPE_RECTANGLE) {
                Clay_Color c = cmd->renderData.rectangle.backgroundColor;
                SDL_SetRenderDrawColor(renderer, (Uint8)c.r, (Uint8)c.g, (Uint8)c.b, (Uint8)c.a);
                SDL_FRect rect = { cmd->boundingBox.x, cmd->boundingBox.y, cmd->boundingBox.width, cmd->boundingBox.height };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
