#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "Vector2D.h"

class Engine {
    public: 
    bool Initialize();
    void Run();
    void Shutdown();

    private:
    void ProcessInput();
    void Update();
    void Render();

    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* spriteSheet;

    Vector2D playerPos;
    Vector2D cameraPos;
    Vector2D cameraVelocity;
    bool isDwarfSelected;
    bool isRunning;

    float square_x;
    float square_y; 
    float square_speed;
    Uint64 last_time;
    float delta_time;

};
