#include <stdio.h>
#include "raylib.h"
#include "game.h"
#include "config.h"
#include "map.h"
#include "player.h"
#include "ghost.h"

static Joueur joueur;
static Fantome fantomes[NB_FANTOMES];
static int compteur = 0;     /* pour ralentir le jeu */
static int fin = 0;          /* 0 = en cours, 1 = gagné, 2 = perdu */

void jeu_init(void)
{
    map_init();
    joueur_init(&joueur);
    fantome_init(&fantomes[0], 9, 9);
    fantome_init(&fantomes[1], 11, 9);
    fin = 0;
}

void jeu_mettre_a_jour(void)
{
    int i;

    /* recommencer avec la touche R */
    if (IsKeyPressed(KEY_R)) {
        jeu_init();
        return;
    }
    if (fin != 0) {
        return;
    }

    /* lecture du clavier */
    if (IsKeyDown(KEY_RIGHT)) { joueur.dx = 1;  joueur.dy = 0; }
    if (IsKeyDown(KEY_LEFT))  { joueur.dx = -1; joueur.dy = 0; }
    if (IsKeyDown(KEY_DOWN))  { joueur.dx = 0;  joueur.dy = 1; }
    if (IsKeyDown(KEY_UP))    { joueur.dx = 0;  joueur.dy = -1; }

    /* on bouge une case tous les 8 images */
    compteur++;
    if (compteur < 8) {
        return;
    }
    compteur = 0;

    joueur_deplacer(&joueur);
    for (i = 0; i < NB_FANTOMES; i++) {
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
    DrawCircle(joueur.x * TAILLE + TAILLE / 2, joueur.y * TAILLE + TAILLE / 2,
               TAILLE / 2 - 2, YELLOW);

    /* fantômes */
    for (i = 0; i < NB_FANTOMES; i++) {
        DrawCircle(fantomes[i].x * TAILLE + TAILLE / 2,
                   fantomes[i].y * TAILLE + TAILLE / 2,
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