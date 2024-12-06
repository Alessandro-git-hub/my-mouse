#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h> 
#include <stdio.h> 
#include "input.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <map_file>\n", argv[0]);
        return 1;
    }

    Labyrinth lab;
    if (!parse_input(argv[1], &lab)) {
        return 1;
    }

    printf("Rows: %d, Cols: %d\n", lab.rows, lab.cols);
    printf("Full: %c, Empty: %c, Path: %c, Entry: %c, Exit: %c\n",
           lab.full, lab.empty, lab.path, lab.entry, lab.exit);

    printf("Labyrinth Map:\n");
    for (int i = 0; i < lab.rows; i++) {
        printf("%s\n", lab.map[i]);
    }

    free_labyrinth(&lab);

    return 0;
}