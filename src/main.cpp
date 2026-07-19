#include "Engine.h"

int main(int argc, char* argv[]) {

    Engine gameEngine;

    // If the engine powers up successfully, run the loop
    if (gameEngine.Initialize()) {
        gameEngine.Run();
    }

    // Once the loop breaks, shut the power down
    gameEngine.Shutdown();
    
    return 0;

}