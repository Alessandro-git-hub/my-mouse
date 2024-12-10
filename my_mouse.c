#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h> 
#include <stdio.h> 
#include "input.h"
#include "walk_trough_labyrinth_functions.h"


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <map_file>\n", argv[0]);
        return 1;
    }

    Labyrinth lab;
    if (!parse_input(argv[1], &lab)) {
        return 1;
    }

    position start = {-1, -1};
    position end = {-1, -1};

    for (int row = 0; row < lab.rows; row++) {
        for (int col = 0; col < lab.cols; col++) {
            if (lab.map[row][col] == lab.entry) {
                start.x = row;
                start.y = col;
            }
            if (lab.map[row][col] == lab.exit) {
                end.x = row;
                end.y = col;
            }
        }
    }

    if (start.x == -1 || end.x == -1) {
        fprintf(stderr, "MAP ERROR");
        free_labyrinth(&lab);
        return 1;
    }

    int result = find_shortest_path(&lab, start, end);
    if (result) {
        printf("%d STEPS\n", result);
    } else {
        printf("No path found.\n");
    }

    free_labyrinth(&lab);

    return 0;
}