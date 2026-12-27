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

#endif // MAP_H