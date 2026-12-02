#ifndef PACMAN_PLAYER_H
#define PACMAN_PLAYER_H

typedef struct {
    int x;          /* colonne */
    int y;          /* ligne */
    int dx;         /* direction actuelle */
    int dy;
    int score;
    int vies;
} Joueur;

void joueur_init(Joueur *j);
void joueur_deplacer(Joueur *j);

#endif