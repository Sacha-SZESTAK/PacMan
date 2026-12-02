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
    static const int directions[4][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };
    int libres[4][2];
    int choix[4][2];
    int nb_libres = 0;
    int nb_choix = 0;
    int i;

    for (i = 0; i < 4; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];

        if (!map_est_mur(f->x + dx, f->y + dy)) {
            libres[nb_libres][0] = dx;
            libres[nb_libres][1] = dy;
            nb_libres++;
        }
    }

    if (nb_libres == 0) {
        return;
    }

    if (nb_libres >= 3) {
        /* À une intersection, prendre une sortie perpendiculaire. */
        for (i = 0; i < nb_libres; i++) {
            if (libres[i][0] * f->dx + libres[i][1] * f->dy == 0) {
                choix[nb_choix][0] = libres[i][0];
                choix[nb_choix][1] = libres[i][1];
                nb_choix++;
            }
        }

        if (nb_choix > 0) {
            int direction = rand() % nb_choix;
            f->dx = choix[direction][0];
            f->dy = choix[direction][1];
        }
    } else if (map_est_mur(f->x + f->dx, f->y + f->dy)) {
        /* Devant un mur, tourner si possible, sinon faire demi-tour. */
        for (i = 0; i < nb_libres; i++) {
            if (libres[i][0] * f->dx + libres[i][1] * f->dy == 0) {
                choix[nb_choix][0] = libres[i][0];
                choix[nb_choix][1] = libres[i][1];
                nb_choix++;
            }
        }

        if (nb_choix == 0) {
            for (i = 0; i < nb_libres; i++) {
                choix[nb_choix][0] = libres[i][0];
                choix[nb_choix][1] = libres[i][1];
                nb_choix++;
            }
        }

        {
            int direction = rand() % nb_choix;
            f->dx = choix[direction][0];
            f->dy = choix[direction][1];
            return;
        }
    }

    f->x += f->dx;
    f->y += f->dy;
}
