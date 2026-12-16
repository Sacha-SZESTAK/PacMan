#include <stdio.h>
#include "raylib.h"
#include "game.h"
#include "config.h"
#include "map.h"
#include "player.h"
#include "ghost.h"

#define DELAI_DEPLACEMENT 0.18f

static Joueur joueur;
static Fantome fantomes[NB_FANTOMES];
static float temps_avant_deplacement = 0.0f;
static float joueur_depart_x;
static float joueur_depart_y;
static float fantomes_depart_x[NB_FANTOMES];
static float fantomes_depart_y[NB_FANTOMES];
static float souris_deplacement_x;
static float souris_deplacement_y;
static int fin = 0;          /* 0 = en cours, 1 = gagné, 2 = perdu */

void jeu_init(void)
{
    map_init();
    joueur_init(&joueur);
    fantome_init(&fantomes[0], 9, 9);
    fantome_init(&fantomes[1], 11, 9);
    joueur_depart_x = (float)joueur.x;
    joueur_depart_y = (float)joueur.y;
    for (int i = 0; i < NB_FANTOMES; i++) {
        fantomes_depart_x[i] = (float)fantomes[i].x;
        fantomes_depart_y[i] = (float)fantomes[i].y;
    }
    temps_avant_deplacement = 0.0f;
    souris_deplacement_x = 0.0f;
    souris_deplacement_y = 0.0f;
    fin = 0;
}

void jeu_mettre_a_jour(int controle_souris)
{
    int i;
    int direction_x = joueur.dx;
    int direction_y = joueur.dy;

    /* recommencer avec la touche R */
    if (IsKeyPressed(KEY_R)) {
        jeu_init();
        return;
    }
    temps_avant_deplacement += GetFrameTime();
    if (fin != 0) {
        return;
    }

    if (controle_souris) {
        Vector2 mouvement = GetMouseDelta();
        float abs_x, abs_y;

        souris_deplacement_x += mouvement.x;
        souris_deplacement_y += mouvement.y;
        abs_x = souris_deplacement_x < 0.0f
            ? -souris_deplacement_x : souris_deplacement_x;
        abs_y = souris_deplacement_y < 0.0f
            ? -souris_deplacement_y : souris_deplacement_y;

        if (abs_x + abs_y >= 8.0f) {
            if (abs_x > abs_y) {
                direction_x = souris_deplacement_x > 0.0f ? 1 : -1;
                direction_y = 0;
            } else {
                direction_x = 0;
                direction_y = souris_deplacement_y > 0.0f ? 1 : -1;
            }
            souris_deplacement_x = 0.0f;
            souris_deplacement_y = 0.0f;
        }
    } else {
        souris_deplacement_x = 0.0f;
        souris_deplacement_y = 0.0f;
        if (IsKeyDown(KEY_RIGHT)) { direction_x = 1;  direction_y = 0; }
        if (IsKeyDown(KEY_LEFT))  { direction_x = -1; direction_y = 0; }
        if (IsKeyDown(KEY_DOWN))  { direction_x = 0;  direction_y = 1; }
        if (IsKeyDown(KEY_UP))    { direction_x = 0;  direction_y = -1; }
    }

    if ((direction_x != joueur.dx || direction_y != joueur.dy)
        && !map_est_mur(joueur.x + direction_x, joueur.y + direction_y)) {
        joueur.dx = direction_x;
        joueur.dy = direction_y;
    }

    if (temps_avant_deplacement < DELAI_DEPLACEMENT) {
        return;
    }
    temps_avant_deplacement -= DELAI_DEPLACEMENT;

    joueur_depart_x = (float)joueur.x;
    joueur_depart_y = (float)joueur.y;
    joueur_deplacer(&joueur);
    for (i = 0; i < NB_FANTOMES; i++) {
        fantomes_depart_x[i] = (float)fantomes[i].x;
        fantomes_depart_y[i] = (float)fantomes[i].y;
        fantome_deplacer(&fantomes[i]);
    }

    /* collision avec un fantôme */
    for (i = 0; i < NB_FANTOMES; i++) {
        if (fantomes[i].x == joueur.x && fantomes[i].y == joueur.y) {
            joueur.vies--;
            joueur.x = 10;
            joueur.y = 15;
            joueur.dx = 0;
            joueur.dy = 0;
            joueur_depart_x = (float)joueur.x;
            joueur_depart_y = (float)joueur.y;
            if (joueur.vies <= 0) {
                fin = 2;
            }
        }
    }

    if (pastilles_restantes == 0) {
        fin = 1;
    }
}

void jeu_dessiner(void)
{
    int x, y, i;
    char texte[64];
    float progression = temps_avant_deplacement / DELAI_DEPLACEMENT;
    float joueur_x, joueur_y;

    if (progression > 1.0f) {
        progression = 1.0f;
    }
    joueur_x = joueur_depart_x + (joueur.x - joueur_depart_x) * progression;
    joueur_y = joueur_depart_y + (joueur.y - joueur_depart_y) * progression;

    BeginDrawing();
    ClearBackground(BLACK);

    /* la carte */
    for (y = 0; y < LIGNES; y++) {
        for (x = 0; x < COLONNES; x++) {
            if (carte[y][x] == 1) {
                DrawRectangle(x * TAILLE, y * TAILLE, TAILLE, TAILLE, BLUE);
            } else if (carte[y][x] == 2) {
                DrawCircle(x * TAILLE + TAILLE / 2, y * TAILLE + TAILLE / 2, 3, WHITE);
            }
        }
    }

    /* pacman */
    DrawCircle((int)(joueur_x * TAILLE + TAILLE / 2),
               (int)(joueur_y * TAILLE + TAILLE / 2),
               TAILLE / 2 - 2, YELLOW);

    /* fantômes */
    for (i = 0; i < NB_FANTOMES; i++) {
        float fantome_x = fantomes_depart_x[i]
            + (fantomes[i].x - fantomes_depart_x[i]) * progression;
        float fantome_y = fantomes_depart_y[i]
            + (fantomes[i].y - fantomes_depart_y[i]) * progression;

        DrawCircle((int)(fantome_x * TAILLE + TAILLE / 2),
                   (int)(fantome_y * TAILLE + TAILLE / 2),
                   TAILLE / 2 - 2, RED);
    }

    /* score et vies */
    sprintf(texte, "Score : %d   Vies : %d", joueur.score, joueur.vies);
    DrawText(texte, 10, LIGNES * TAILLE + 10, 20, WHITE);

    if (fin == 1) {
        DrawText("GAGNE ! (R pour rejouer)", 60, 200, 24, GREEN);
    }
    if (fin == 2) {
        DrawText("PERDU ! (R pour rejouer)", 60, 200, 24, RED);
    }

    EndDrawing();
}