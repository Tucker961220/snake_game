#include "raylib.h"
#include "game.h"




int main(void) {
    // Initialize window
    const int screenWidth = 600;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "snake");
    SetTargetFPS(60); // Lock game loop to 60 frames per second

    // Initialize game
    GameState game;
    game.currentStatus = READY;
    game.mapWidth = 20;
    game.mapHeight = 20;
    game.score = 0;


    // 2. Main game loop
    while (!WindowShouldClose()) { // Detects ESC key or window close button
        // toggle scene by status
        switch(game.currentStatus){
            case READY:
                ReadyScene(&game);
                break;
            case PLAYING:
                PlayingScene(&game);
                break;
            case DEFEAT:
                DefeatScene(&game);
                break;
        }
        
    }

    // 3. De-Initialization
    CloseWindow(); // Close window and OpenGL context

    return 0;
}
