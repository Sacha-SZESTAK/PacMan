#ifndef PACMAN_MAP_H
#define PACMAN_MAP_H

#include "config.h"

/* Contenu d'une case : 0 vide, 1 mur, 2 pastille */
extern int carte[LIGNES][COLONNES];
extern int pastilles_restantes;

void map_init(void);
int map_est_mur(int x, int y);

#endif