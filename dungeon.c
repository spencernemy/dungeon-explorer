/**
 * dungeon.c
 * Author: Spencer Niemeyer
 * Description: A C-based dungeon simulation that uses pointer arithmetic 
 * to generate, explore, and navigate a randomized 2D environment.
 */
#include "dungeon.h"
static int find_player(char *dungeon, int rows, int cols, char returnVal);

// Generates dungeon 2D array
void generate_dungeon(char *dungeon, int rows, int cols) {
    int randInt, randRow, randCol;
    for (int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            randInt = rand() % 100;
            if (randInt < 30)
                *(dungeon + i * cols + j) = '#';
            else
                *(dungeon + i * cols + j) = '.';
        }
    }
    // Sets random item = to 'S' (start)
    do { // Do while loop to ensure placed on path
        randRow = rand() % rows;
        randCol = rand() % cols;
    } while (*(dungeon + randRow * cols + randCol) != '.');
    *(dungeon + randRow * cols + randCol) = 'S';
    
    // Sets random item = to 'E' (exit)
    do {
        randRow = rand() % rows;
        randCol = rand() % cols;
    } while (*(dungeon + randRow * cols + randCol) != '.');
    *(dungeon + randRow * cols + randCol) = 'E';
}

// Prints dungeon in readable format
void print_dungeon(const char *dungeon, int rows, int cols) {
    printf("Dungeon (%dx%d):\n", SIZE, SIZE);
    for (int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            printf("%c ", *(dungeon + i * cols + j));
        }
        printf("\n");
    }
    printf("\n");
}

// Counts amt of walls, paths, starts, and exits
void count_elements(const char *dungeon, int rows, int cols,
                        int *wall_count, int *path_count,
                        int *start_count, int *exit_count) {
    *wall_count = *path_count = *start_count = *exit_count = 0; // Resets counts

    for (int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            char cell = *(dungeon + i * cols + j);

            if (cell == '#') (*wall_count)++;
            else if (cell == '.') (*path_count)++;
            else if (cell == 'S') (*start_count)++;
            else if (cell == 'E') (*exit_count)++;
        }
    }
}

// Prints wall count, path count, start coords, and exit coords. (count_elements() must be executed first)
void print_element_counts(char *dungeon, int rows, int cols, int wall_count, int path_count) {
    int sRow, sCol, eRow, eCol;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
                char cell = *(dungeon + i * cols + j);
                if (cell == 'S') sRow = i, sCol = j;
                else if (cell == 'E') eRow = i, eCol = j;
        }
    }
    printf("Walls: %d\nPaths: %d\nStart: (%d,%d)\nExit: (%d,%d)\n\n", wall_count, path_count, sRow, sCol, eRow, eCol);
}

// Finds the first path cell in the dungeon
void find_first_path(const char *dungeon, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (*(dungeon + i * cols + j) == '.') {
                printf("Row, Column of first path cell: %d, %d\n\n", i, j);
                return;
            }
        }
    }
}

// Gameplay loop
void move_player(char *dungeon, int rows, int cols) {
    while (1) {
        int playerRow = find_player(dungeon, rows, cols, 'r');
        int playerCol = find_player(dungeon, rows, cols, 'c');

        char user_choice;
        printf("Move (w/a/s/d, q to quit): ");
        scanf(" %c", &user_choice);

        // Exit program
        if (user_choice == 'q') {
            printf("You quit :( Goodbye.\n");
            break;
        }

        // Update & validate coord values
        int newRow = playerRow;
        int newCol = playerCol;
        if (user_choice == 'w') newRow--;
        else if (user_choice == 'a') newCol--;
        else if (user_choice == 's') newRow++;
        else if (user_choice == 'd') newCol++;
        else {
            printf("INVALID MOVE\n");
            continue; // restart loop
        }

        // New coord bounds check
        if (newRow < 0 || newRow >= rows || newCol < 0 || newCol >= cols) {
            printf("INVALID MOVE\n");
            continue;
        }

        char newCell = *(dungeon + newRow * cols + newCol);
        
        // Dungeon escape success
        if (newCell == 'E') {
            printf("Congratulations! You escaped the dungeon!\n");
            break;
        }

        if (newCell != '.' && newCell != 'E') {
            printf("INVALID MOVE\n");
            continue;
        } else {
            *(dungeon + newRow * cols + newCol) = 'S';
            *(dungeon + playerRow * cols + playerCol) = '.';
        }

        print_dungeon(dungeon, SIZE, SIZE); // Print dungeon after each move
    }
}

// Static helper variable, returns row or column of player depending on returnVal
static int find_player(char *dungeon, int rows, int cols, char returnVal) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            char cell = *(dungeon + i * cols + j);
            if (cell == 'S') {
                if (returnVal == 'r') return i;
                else if (returnVal == 'c') return j;
            }
        }
    }
    return -1;
}
