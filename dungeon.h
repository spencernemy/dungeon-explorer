#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 6

// Function prototypes
void generate_dungeon(char *dungeon, int rows, int cols);
void print_dungeon(const char *dungeon, int rows, int cols);
void count_elements(const char *dungeon, int rows, int cols,
                        int *wall_count, int *path_count,
                        int *start_count, int *exit_count);
void print_element_counts(char *dungeon, int rows, int cols, int wall_count, int path_count);
void find_first_path(const char *dungeon, int rows, int cols);
void move_player(char *dungeon, int rows, int cols);