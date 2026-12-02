#include "raylib.h"

int main(void)
{
    InitWindow(800, 600, "Pacman");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Ca marche !", 300, 280, 30, YELLOW);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}