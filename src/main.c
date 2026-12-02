#include "raylib.h"
#include "config.h"
#include "game.h"

int main(void)
{
    InitWindow(COLONNES * TAILLE, LIGNES * TAILLE + 40, "PacMan");
    SetTargetFPS(60);

    jeu_init();

    while (!WindowShouldClose()) {
        jeu_mettre_a_jour();
        jeu_dessiner();
    }

    CloseWindow();
    return 0;
}