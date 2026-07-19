#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "Vector2D.h"
#include "World.h"
#include "Character.h"

class Engine {
    public: 
    bool Initialize();
    void Run();
    void Shutdown();

    private:
    void ProcessInput();
    void Update();
    void Render();
    void RenderWorldNode(const WorldNode& node);
    void RenderCharacter(const Character& character);
    void RenderCharacterPanel();
    

    Vector2D WorldToScreen(const Vector2D& worldPosition) const;

    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* spriteSheet;

    Vector2D cameraPos;
    Vector2D cameraVelocity;

    World world;

    const Character* selectedCharacter;
    const WorldNode* selectedNode;

    float simulationAccumulator {0.0f};
    
    bool isRunning;

    Uint64 last_time;

};
