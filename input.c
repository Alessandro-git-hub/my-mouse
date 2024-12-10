#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h> 
#include "input.h"

char *read_file_to_buffer(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "ERROR: Failed to open file");
        return NULL;
    }

    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size == -1) {
        fprintf(stderr, "ERROR: Failed to get file size");
        close(fd);
        return NULL;
    }
    lseek(fd, 0, SEEK_SET);

    char *buffer = malloc(file_size + 1);
    if (!buffer) {
        fprintf(stderr, "ERROR: Failled to allocate memory");
        close(fd);
        return NULL;
    }

    ssize_t bytes_read = read(fd, buffer, file_size);
    if (bytes_read == -1) {
        fprintf(stderr, "ERROR: Failed to read file");
        free(buffer);
        close(fd);
        return NULL;
    }

    buffer[bytes_read] = '\0';

    close(fd);
    return buffer;
}


int parse_header(char *header, Labyrinth *lab) {
    char *x_pos = strchr(header, 'x');
    if (!x_pos) {
        fprintf(stderr, "MAP ERROR");
        return 0;
    }

    *x_pos = '\0';
    lab->rows = atoi(header);
    lab->cols = atoi(x_pos + 1);

    if (lab->rows <= 0 || lab->cols <= 0 || lab->rows > MAX_SIZE || lab->cols > MAX_SIZE) {
        fprintf(stderr, "MAP ERROR");
        return 0;
    }

    char *cursor = x_pos + 1;
    while (*cursor && (*cursor == ' ' || (*cursor >= '0' && *cursor <= '9'))) cursor++;

    if (strlen(cursor) < 5) {
        fprintf(stderr, "MAP ERROR");
        return 0;
    }

    lab->full = cursor[0];
    lab->empty = cursor[1];
    lab->path = cursor[2];
    lab->entry = cursor[3];
    lab->exit = cursor[4];
    
    return 1;
}

int allocate_map(Labyrinth *lab) {
    lab->map = malloc(lab->rows * sizeof(char *));

    if (!lab->map) {
        fprintf(stderr, "ERROR: Failled to allocate memory");
        return 0;
    }
    
    return 1;
}

int parse_map_lines(char *cursor, Labyrinth *lab) {
    for (int i = 0; i < lab->rows; i++) {
        char *line_start = cursor;
        cursor = strchr(cursor, '\n');
        if (!cursor && i < lab->rows - 1) {
            fprintf(stderr, "MAP ERROR");
            return 0;
        }

        if ((cursor - line_start) != lab->cols) {
            fprintf(stderr, "MAP ERROR");
            return 0; 
        }

        lab->map[i] = malloc((lab->cols + 1) * sizeof(char));
        if (!lab->map[i]) {
            fprintf(stderr, "ERROR: Memory allocation failed");
            for (int j = 0; j < i; j++) {
                free(lab->map[j]);
            }
            free(lab->map);
            return 0;
        }

        strncpy(lab->map[i], line_start, lab->cols);
        lab->map[i][lab->cols] = '\0';

        cursor++;
    }
    return 1;
}

int validate_map(const Labyrinth *lab) {
    int entry_count = 0;
    int exit_count = 0;

    for (int row = 0; row < lab->rows; row++) {
        if ((int)strlen(lab->map[row]) != lab->cols) {
            fprintf(stderr, "MAP ERROR");
            return 0;
        }

        for (int col = 0; col < lab->cols; col++) {
            char current_char = lab->map[row][col];
            if (current_char == lab->entry) {
                entry_count++;
            } else if (current_char == lab->exit) {
                exit_count++;
            } else if (current_char != lab->full && current_char != lab->empty && current_char != lab->path) {
                fprintf(stderr, "MAP ERROR");
                return 0;
            }
        }
    }

    if (entry_count != 1) {
        fprintf(stderr, "MAP ERROR");
        return 0;
    }

    if (exit_count != 1) {
        fprintf(stderr, "MAP ERROR");
        return 0;
    }

    return 1;
}

int parse_input(const char *filename, Labyrinth *lab) {
    char *file_content = read_file_to_buffer(filename);
    if (!file_content) {
        return 0;
    }

    char *cursor = file_content;
    char *header_end = strchr(cursor, '\n');
    if (!header_end) {
        fprintf(stderr, "MAP ERROR");
        free(file_content);
        return 0;
    }
    *header_end = '\0';
    if (!parse_header(cursor, lab)) {
        free(file_content);
        return 0;
    }

    cursor = header_end + 1;

    if (!allocate_map(lab)) {
        free(file_content);
        return 0;
    }

    if (!parse_map_lines(cursor, lab)) {
        free_labyrinth(lab);
        free(file_content);
        return 0;
    }

    free(file_content);

    if (!validate_map(lab)) {
        free_labyrinth(lab);
        return 0;
    }

    return 1;
}

void free_labyrinth(Labyrinth *lab) {
    if (!lab->map) return;

    for (int i = 0; i < lab->rows; i++) {
        free(lab->map[i]);
    }

    free(lab->map);
    lab->map = NULL;
}