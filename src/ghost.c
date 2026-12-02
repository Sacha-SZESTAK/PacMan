#include <stdlib.h>
#include "ghost.h"
#include "map.h"

void fantome_init(Fantome *f, int x, int y)
{
    f->x = x;
    f->y = y;
    f->dx = 1;
    f->dy = 0;
}

void fantome_deplacer(Fantome *f)
{
    int nx = f->x + f->dx;
    int ny = f->y + f->dy;
    int choix;

    if (!map_est_mur(nx, ny)) {
        f->x = nx;
        f->y = ny;
    } else {
        /* mur devant : on choisit une nouvelle direction au hasard */
        choix = rand() % 4;
        if (choix == 0) { f->dx = 1;  f->dy = 0; }
        if (choix == 1) { f->dx = -1; f->dy = 0; }
        if (choix == 2) { f->dx = 0;  f->dy = 1; }
        if (choix == 3) { f->dx = 0;  f->dy = -1; }
    }
}