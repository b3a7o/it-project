#ifndef MAP_H
#define MAP_H

// Map-related declarations

#define MAP_SIZE 9 // Size of the map
#define MAP_CAMP_ROW 4
#define MAP_CAMP_COL 4 // Position row-column of the camp

typedef enum {
    TERRAIN_BEACH,
    TERRAIN_FOREST,
    TERRAIN_SWAMP,
    TERRAIN_HILL,
    TERRAIN_SPRING,
    TERRAIN_PATH,
    TERRAIN_CAMP,
    TERRAIN_SHIPWRECK,
    TERRAIN_CAVE,
    TERRAIN_DEN,
    TERRAIN_LIGHTHOUSE
} Terrain; // Enum for the different types of terrain

typedef enum {
    TILE_HIDDEN,
    TILE_REVEALED,
    TILE_VISITED
} TileState; // Enum for the different states of a tile 

typedef struct {
    Terrain terrain;
    TileState state;
} Tile; // Structure representing a tile on the map

typedef struct {
    Tile grid[MAP_SIZE][MAP_SIZE];
} Map; // Structure representing the map

// Function declarations

void map_generate(Map *map); // Generates the map

void map_print(Map map, int castaway_row, int castaway_col); // Prints the map

void map_reveal(Map *map, int row, int col); // Reveals a single tile

void map_reveal_around(Map *map, int row, int col); // Reveals the 8 tiles around

void map_reveal_path(Map *map, int row, int col); // Reveals the paths

void map_reveal_all(Map *map); // Reveals the entire map when the cheat is activated

int map_find(Map map, Terrain terrain, int *row, int *col);
// Finds the position of a specific terrain on the map and tells us if it found it with the int

#endif // MAP_H