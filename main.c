#include "dungeon.h"

int main(void) {
    srand(time(NULL)); // Seed the rand
    char dungeon[SIZE][SIZE];
    int wall_count = 0, path_count = 0, start_count = 0, exit_count = 0;

    // Generate and print dungeon grid
    generate_dungeon(*dungeon, SIZE, SIZE);
    print_dungeon(*dungeon, SIZE, SIZE);
    
    // Count amt of wall, path, start, and exit cells
    count_elements(*dungeon, SIZE, SIZE, &wall_count, &path_count, &start_count, &exit_count);
    
    // Print wall & path counts, as well as start & end coordinates
    print_element_counts(*dungeon, SIZE, SIZE, wall_count, path_count);
    
    // User input movement loop
    move_player(*dungeon, SIZE, SIZE);

    return 0;
}