#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "walk_trough_labyrinth_functions.h"

int row_directions[] = {-1, 0, 0, 1};
int column_directions[] = {0, -1, 1, 0};

bool is_valid(int x, int y, Labyrinth *lab, bool **visited) {
    if (x < 0 || x >= lab->rows || y < 0 || y >= lab->cols) {
        return false;
    }

    if (visited[x][y]) {
        return false;
    }

    if (lab->map[x][y] == lab->full) {
        return false;
    }

    return true;
}

void add_position_to_queue(position *queue, int *rear, position pos) {
    queue[(*rear)++] = pos;
}

position remove_position_from_queue(position *queue, int *front) {
    return queue[(*front)++];
}

void free_visited(bool **visited, int rows) {
    for (int i = 0; i < rows; i++) {
        free(visited[i]);
    }
    free(visited);
}


void print_map(Labyrinth *lab) {
    printf("%dx%d%c%c%c%c%c\n", lab->rows, lab->cols, lab->full, lab->empty, lab->path, lab->entry, lab->exit);

    for (int i = 0; i < lab->rows; i++) {
        printf("%s\n", lab->map[i]);
    }
}


int find_shortest_path(Labyrinth *lab, position start, position end) {
    bool **visited = (bool **)malloc(lab->rows * sizeof(bool *));
    position **previous = (position **)malloc(lab->rows * sizeof(position *));
    
    for (int i = 0; i < lab->rows; i++) {
        visited[i] = (bool *)malloc(lab->cols * sizeof(bool));
        previous[i] = (position *)malloc(lab->cols * sizeof(position));
        memset(visited[i], 0, lab->cols * sizeof(bool)); // Initialize visited array
    }

    position *queue = (position *)malloc(lab->rows * lab->cols * sizeof(position));
    int front = 0, rear = 0;
    queue[rear++] = start;
    visited[start.x][start.y] = true;
    previous[start.x][start.y] = (position){-1, -1};
    
    int steps = -2;
    
    while (front < rear) {
        position current = queue[front++];

        if (current.x == end.x && current.y == end.y) {
            position p = current;

            while (p.x != -1 && p.y != -1) {
                if (lab->map[p.x][p.y] != lab->entry && lab->map[p.x][p.y] != lab->exit) {
                    lab->map[p.x][p.y] = lab->path; 
                }
                p = previous[p.x][p.y];
                steps++; 
            }

            print_map(lab);

            return steps;
        }
        
        for (int i = 0; i < 4; i++) {
            int new_x = current.x + row_directions[i];
            int new_y = current.y + column_directions[i];

            if (is_valid(new_x, new_y, lab, visited)) {
                visited[new_x][new_y] = true;
                previous[new_x][new_y] = current;
                queue[rear++] = (position){new_x, new_y};
            }
        }
    }

    return 0;
}