#include "Engine.h"
#include <iostream>
#include <string>

std::string WorldNodeTypeToString(WorldNodeType type) {
    switch (type) {
        case WorldNodeType::ManaWell:
            return "Mana Well";

        case WorldNodeType::House:
            return "House";

        case WorldNodeType::Workshop:
            return "Workshop";
    }

    return "Unknown";
}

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


    spriteSheet = IMG_LoadTexture(renderer, "assets/Characters.png");
    if (!spriteSheet) {
        std::cout << "Failed to load Image! Error: " << SDL_GetError() << std::endl;
        return false;
    }

    cameraPos = Vector2D(0.0f, 0.0f);
    world.InitializeTestWorld();
    world.InitializeTestCharacters();

    selectedCharacter = nullptr;
    selectedNode = nullptr;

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

                const WorldNode* clickedNode = world.GetNodeAtPosition(mouseWorld);

                if (clickedNode != nullptr) {
                    std::string nodeName = WorldNodeTypeToString(clickedNode->type);
                    selectedNode = clickedNode;
                    SDL_SetWindowTitle(window, nodeName.c_str());
                    
                }
                else {
                    selectedNode = nullptr;
                } 
                
                const Character* clickedCharacter = world.GetCharacterAtPosition(mouseWorld);
                selectedCharacter = clickedCharacter;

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
    float deltaTime = (current_time - last_time) / 1000.0f;
    last_time = current_time;
    cameraPos = cameraPos + (cameraVelocity * deltaTime);
    
    simulationAccumulator += deltaTime;
    const float fixedTimeStep = 0.1f;

    while (simulationAccumulator >= fixedTimeStep) {
        world.Update(fixedTimeStep);
        simulationAccumulator -= fixedTimeStep;
    }
    
}

void Engine::Render() {
    SDL_SetRenderDrawColor(renderer, 187, 215, 255, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    for (const WorldNode& node : world.GetNodes()) {
        RenderWorldNode(node);
    }

    for (const Character& character : world.GetCharacters()) {
        RenderCharacter(character);
    }

    RenderCharacterPanel();
    SDL_RenderPresent(renderer);
    
}

void Engine::RenderWorldNode(const WorldNode& node) {
    switch (node.type) {
        case WorldNodeType::ManaWell:
            SDL_SetRenderDrawColor(renderer, 80, 100, 221, 255);
            break;

        case WorldNodeType::House:
            SDL_SetRenderDrawColor(renderer, 125, 82, 66, 255);
            break;

        case WorldNodeType::Workshop:
            SDL_SetRenderDrawColor(renderer, 53, 24, 32, 255);
            break;
    }

    Vector2D nodeScreenPos = WorldToScreen(node.position);
    SDL_FRect rect = { nodeScreenPos.x, nodeScreenPos.y, node.size.x, node.size.y };
    SDL_RenderFillRect(renderer, &rect);
    if (selectedNode == &node) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0 , 255);
        SDL_RenderRect(renderer, &rect);
    }

}

void Engine::RenderCharacter(const Character& character) {
    SDL_FRect srcRect;
    srcRect.x = character.spritePos.x;
    srcRect.y = character.spritePos.y;
    srcRect.w = 32.0f;
    srcRect.h = 32.0f;
    Vector2D screenPos = WorldToScreen(character.worldPos);

    SDL_FRect destRect;
    destRect.x = screenPos.x;
    destRect.y = screenPos.y;
    destRect.w = character.size.x;
    destRect.h = character.size.y;
    SDL_RenderTexture(renderer, spriteSheet, &srcRect, &destRect);
    if (selectedCharacter == &character) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderRect(renderer, &destRect);
    }
}

void Engine::RenderCharacterPanel() {
    if (selectedCharacter == nullptr) {
        return;
    }
    SDL_FRect panelRect = {
        560.0f,
        0.0f,
        240.0f,
        600.0f
    };
   
    SDL_SetRenderDrawColor(renderer, 35, 38, 48, 255);
    SDL_RenderFillRect(renderer, &panelRect);

    SDL_SetRenderDrawColor(renderer, 235, 235, 240, 255);

    SDL_RenderDebugTextFormat(
        renderer,
        580.0f,
        24.0f,
        "ID: %d",
        selectedCharacter->id
    );

        SDL_RenderDebugTextFormat(
        renderer,
        580.0f,
        44.0f,
        "Name: %s",
        selectedCharacter->name.c_str()

    );

    std::string selectedSpecies = SpeciesToString(selectedCharacter->species);
    SDL_RenderDebugTextFormat(
        renderer,
        580.0f,
        64.0f,
        "Species: %s",
        selectedSpecies.c_str()
    );

    std::string selectedFaction = FactionToString(selectedCharacter->faction);
    SDL_RenderDebugTextFormat(
        renderer,
        580.0f,
        84.0f,
        "Faction: %s",
        selectedFaction.c_str()
    );

    std::string selectedMagicalPath = MagicalPathToString(selectedCharacter->magicalPath);
    SDL_RenderDebugTextFormat(
        renderer,
        580.0f,
        104.0f,
        "Magical Path: %s",
        selectedMagicalPath.c_str()
    );

    std::string selectedJob = JobToString(selectedCharacter->job);
    SDL_RenderDebugTextFormat(
        renderer,
        580.0f,
        124.0f,
        "Job: %s",
        selectedJob.c_str()
    );
    
    SDL_RenderDebugTextFormat(
        renderer,
        580.0f,
        144.0f,
        "Mana: %.0f / %.0f",
        selectedCharacter->currentMana,
        selectedCharacter->maximumMana
    );


}



Vector2D Engine::WorldToScreen(const Vector2D& worldPosition) const {
    return worldPosition - cameraPos;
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
