#include "raylib.h"
#include "config.h"
#include "game.h"


static int menu(void)
{
    int controle_souris = 0;
    Rectangle bouton_jouer = { 102, 250, 300, 55 };
    Rectangle bouton_controle = { 102, 325, 300, 55 };

    while (!WindowShouldClose()) {
        Vector2 position_souris = GetMousePosition();
        int sur_jouer = CheckCollisionPointRec(position_souris, bouton_jouer);
        int sur_controle = CheckCollisionPointRec(position_souris, bouton_controle);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (sur_jouer) {
                return controle_souris;
            }
            if (sur_controle) {
                controle_souris = !controle_souris;
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("PIXELMAN 2D", 10, 10, 30, WHITE);
        DrawRectangleRec(bouton_jouer, sur_jouer ? DARKGRAY : GRAY);
        DrawText("JOUER", 215, 267, 24, WHITE);
        DrawRectangleRec(bouton_controle, sur_controle ? DARKGRAY : GRAY);
        DrawText(controle_souris ? "CONTROLE : SOURIS" : "CONTROLE : CLAVIER",
                 125, 341, 20, WHITE);
        DrawText("En mode souris, glissez depuis le centre pour tourner.",
                 10, 410, 16, LIGHTGRAY);
        EndDrawing();
    }
    return controle_souris;
}

int main(void)
{
    InitWindow(COLONNES * TAILLE, LIGNES * TAILLE + 40, "PacMan");
    SetTargetFPS(60);

    int controle_souris = menu();

    if (!WindowShouldClose()) {
        if (controle_souris) {
            DisableCursor();
            GetMouseDelta();
        }

        jeu_init();

        while (!WindowShouldClose()) {
            jeu_mettre_a_jour(controle_souris);
            jeu_dessiner();
        }
    }

    EnableCursor();
    CloseWindow();
    return 0;
}