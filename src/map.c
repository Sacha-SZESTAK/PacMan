#include "map.h"

int carte[LIGNES][COLONNES];
int pastilles_restantes = 0;

/* # = mur, . = pastille, espace = vide */
static const char *plan[LIGNES] = {
    "#####################",
    "#.........#.........#",
    "#.###.###.#.###.###.#",
    "#...................#",
    "#.###.#.#####.#.###.#",
    "#.....#...#...#.....#",
    "#####.### # ###.#####",
    "    #.#       #.#    ",
    "#####.# ## ## #.#####",
    "     .  #   #  .     ",
    "#####.# ##### #.#####",
    "    #.#       #.#    ",
    "#####.###.#.###.#####",
    "#.........#.........#",
    "#.###.###.#.###.###.#",
    "#...#.....      ....#",
    "###.#.#.#####.#.#.###",
    "#.....#...#...#.....#",
    "#.#########.#######.#",
    "#...................#",
    "#####################"
};

void map_init(void)
{
    int x, y;
    pastilles_restantes = 0;

    for (y = 0; y < LIGNES; y++) {
        for (x = 0; x < COLONNES; x++) {
            char c = plan[y][x];
            if (c == '#') {
                carte[y][x] = 1;
            } else if (c == '.') {
                carte[y][x] = 2;
                pastilles_restantes++;
            } else {
                carte[y][x] = 0;
            }
        }
    }
}

int map_est_mur(int x, int y)
{
    if (x < 0 || x >= COLONNES || y < 0 || y >= LIGNES) {
        return 1;   /* en dehors de la carte = mur */
    }
    return carte[y][x] == 1;
}