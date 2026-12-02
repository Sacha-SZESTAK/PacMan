#include "player.h"
#include "map.h"

void joueur_init(Joueur *j)
{
    j->x = 10;
    j->y = 15;
    j->dx = 0;
    j->dy = 0;
    j->score = 0;
    j->vies = 3;
}

void joueur_deplacer(Joueur *j)
{
    int nx = j->x + j->dx;
    int ny = j->y + j->dy;

    /* on avance seulement si ce n'est pas un mur */
    if (!map_est_mur(nx, ny)) {
        j->x = nx;
        j->y = ny;
    }

    /* manger une pastille */
    if (carte[j->y][j->x] == 2) {
        carte[j->y][j->x] = 0;
        pastilles_restantes--;
        j->score += 10;
    }
}