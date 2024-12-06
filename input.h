#ifndef INPUT_H
#define INPUT_H

#define MAX_SIZE 1000
#define BUFFER_SIZE 4096

typedef struct {
    int rows;                   
    int cols;                
    char full;                
    char empty;                  
    char path;                  
    char entry;                  
    char exit;                  
    char **map;
} Labyrinth;

int parse_input(const char *filename, Labyrinth *lab);
char *read_file_to_buffer(const char *filename);
int parse_header(char *header, Labyrinth *lab);
int allocate_map(Labyrinth *lab);
int parse_map_lines(char *cursor, Labyrinth *lab);
void free_labyrinth(Labyrinth *lab);
void print_map(const Labyrinth *lab);

#endif