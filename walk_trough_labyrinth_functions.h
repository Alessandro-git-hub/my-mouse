#ifndef walk_trough_labyrinth_functions_h
#define walk_trough_labyrinth_functions_h

#include "input.h"

typedef struct {
    int x;
    int y;
} position;

int find_shortest_path(Labyrinth *lab, position start, position end);
position find_entry(Labyrinth *lab);
position find_exit(Labyrinth *lab);

#endif
