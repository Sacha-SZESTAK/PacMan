#ifndef PACMAN_GHOST_H
#define PACMAN_GHOST_H

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Fantome;

void fantome_init(Fantome *f, int x, int y);
void fantome_deplacer(Fantome *f);

#endif