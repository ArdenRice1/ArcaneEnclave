#include "Engine.h"
#include <iostream>
#include <string>

bool Engine::Initialize() {
    // 1. App Metadata
    SDL_SetAppMetadata("The Arcane Enclave", "1.0", "com.aydenreese.arcaneenclave");

    // 2. Init SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cout << "SDL could not initialize! Error: " << SDL_GetError() << std::endl;
        return false;
    }

    // 3. Create Window & Renderer
    window = SDL_CreateWindow("The Arcane Enclave", 800, 600, 0);
    if (!window) return false;

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) return false;


    spriteSheet = IMG_LoadTexture(renderer, "assets/spritesheet.png");
    if (!spriteSheet) {
        std::cout << "Failed to load Image! Error: " << SDL_GetError() << std::endl;
        return false;
    }

    playerPos = Vector2D(400.0f, 300.0f);
    cameraPos = Vector2D(0.0f, 0.0f);

    isDwarfSelected = false;

    isRunning = true;
    last_time = SDL_GetTicks();
    return true;
}

void Engine::ProcessInput() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            isRunning = false;
        }
        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            Vector2D mouseScreen(event.button.x, event.button.y);
            Vector2D mouseWorld = mouseScreen + cameraPos;

            std::string debugTitle = "World X: " + std::to_string(mouseWorld.x) +
                                    " | World Y: " + std::to_string(mouseWorld.y);
            SDL_SetWindowTitle(window, debugTitle.c_str());
            if (mouseWorld.x >= playerPos.x && mouseWorld.x <= (playerPos.x + 64.0f) &&
                mouseWorld.y >= playerPos.y && mouseWorld.y <= (playerPos.y + 64.0f)) {
                    isDwarfSelected = true;
                }
            else {
                isDwarfSelected = false;
            }
        }
        }
    }


    const bool* keys = SDL_GetKeyboardState(nullptr);
    
    cameraVelocity = Vector2D(0.0f, 0.0f);
    float cameraSpeed = 500.0f;

    if (keys[SDL_SCANCODE_W]) cameraVelocity.y -= cameraSpeed;
    if (keys[SDL_SCANCODE_S]) cameraVelocity.y += cameraSpeed;
    if (keys[SDL_SCANCODE_A]) cameraVelocity.x -= cameraSpeed;
    if (keys[SDL_SCANCODE_D]) cameraVelocity.x += cameraSpeed;
}

void Engine::Update() {
    // Timing
    Uint64 current_time = SDL_GetTicks();
    delta_time = (current_time - last_time) / 1000.0f;
    last_time = current_time;
    cameraPos = cameraPos + (cameraVelocity * delta_time);
    
}

void Engine::Render() {
    SDL_SetRenderDrawColor(renderer, 75, 0, 130, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    
    // Node 1: Located at World Coordinates (200, 200)
    Vector2D node1Screen = Vector2D(200.0f, 200.0f) - cameraPos;
    SDL_FRect node1 = { node1Screen.x, node1Screen.y, 40.0f, 40.0f };
    SDL_RenderFillRect(renderer, &node1);

    // Node 2: Located at World Coordinates (700, 400)
    Vector2D node2Screen = Vector2D(700.0f, 400.0f) - cameraPos;
    SDL_FRect node2 = { node2Screen.x, node2Screen.y, 40.0f, 40.0f };
    SDL_RenderFillRect(renderer, &node2);

    // Node 3: Located at World Coordinates (350, 600)
    Vector2D node3Screen = Vector2D(350.0f, 600.0f) - cameraPos;
    SDL_FRect node3 = { node3Screen.x, node3Screen.y, 40.0f, 40.0f };
    SDL_RenderFillRect(renderer, &node3);

    SDL_FRect srcRect;
    srcRect.x = 0.0f;
    srcRect.y = 0.0f;
    srcRect.w = 32.0f;
    srcRect.h = 32.0f;

    Vector2D screenPos = playerPos - cameraPos;
    SDL_FRect destRect;
    destRect.x = screenPos.x;
    destRect.y = screenPos.y;
    destRect.w = 64.0f;
    destRect.h = 64.0f;

    if (isDwarfSelected) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0 , 255);
        SDL_RenderRect(renderer, &destRect);
    }

    SDL_RenderTexture(renderer, spriteSheet, &srcRect, &destRect);
    SDL_RenderPresent(renderer);
}

void Engine::Run() {
    // The Core Sweep
    while (isRunning) {
        ProcessInput();
        Update();
        Render();
    }
}

void Engine::Shutdown() {
    SDL_DestroyTexture(spriteSheet);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}