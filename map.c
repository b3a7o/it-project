#include <stdio.h>
#include <stdlib.h>
#include "map.h"
#include "utils.h"

int map_find(Map map, Terrain terrain, int *row, int *col)
{
    for (int i = 0; i < MAP_SIZE; i++)
    {
        for (int j = 0; j < MAP_SIZE; j++)
        {
            if (map.grid[i][j].terrain == terrain)
            {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }
    return 0;
}

void map_generate(Map *map)
{

    // Random generation of the map
    for (int i = 0; i < MAP_SIZE; i++)
    {
        for (int j = 0; j < MAP_SIZE; j++)
        {
            map->grid[i][j].state = TILE_HIDDEN; // All tiles are initialized as hidden
            if (i == 0 || i == MAP_SIZE - 1 || j == 0 || j == MAP_SIZE - 1)
            {
                map->grid[i][j].terrain = TERRAIN_BEACH; // if tile is in the border then set it as beach
            }
            else
            {
                int dice = utils_roll_die();
                switch (dice)
                {
                case 1:
                case 2:
                    map->grid[i][j].terrain = TERRAIN_FOREST;
                    break;
                case 3:
                    map->grid[i][j].terrain = TERRAIN_SWAMP;
                    break;
                case 4:
                    map->grid[i][j].terrain = TERRAIN_HILL;
                    break;
                case 5:
                    map->grid[i][j].terrain = TERRAIN_SPRING;
                    break;
                case 6:
                    map->grid[i][j].terrain = TERRAIN_PATH;
                    break;
                }
            }
        }
    }

    // Setting the camp position
    map->grid[MAP_CAMP_ROW][MAP_CAMP_COL].terrain = TERRAIN_CAMP;
    map->grid[MAP_CAMP_ROW][MAP_CAMP_COL].state = TILE_VISITED; // Reveal the camp tile

    // Setting the position of the shipwreck and lighthouse on the beach
    int row, col;
    do
    {
        row = rand() % MAP_SIZE;
        col = rand() % MAP_SIZE;
    } while (map->grid[row][col].terrain != TERRAIN_BEACH);
    map->grid[row][col].terrain = TERRAIN_SHIPWRECK;

    do
    {
        row = rand() % MAP_SIZE;
        col = rand() % MAP_SIZE;
    } while (map->grid[row][col].terrain != TERRAIN_BEACH);
    map->grid[row][col].terrain = TERRAIN_LIGHTHOUSE;

    // Setting the position of the cave and den inside the island
    int distance;
    do
    {
        row = rand() % (MAP_SIZE - 2) + 1;
        col = rand() % (MAP_SIZE - 2) + 1;
        distance = abs(row - MAP_CAMP_ROW) + abs(col - MAP_CAMP_COL);
    } while (distance < 3);
    map->grid[row][col].terrain = TERRAIN_CAVE;

    do
    {
        row = rand() % (MAP_SIZE - 2) + 1;
        col = rand() % (MAP_SIZE - 2) + 1;
        distance = abs(row - MAP_CAMP_ROW) + abs(col - MAP_CAMP_COL);
    } while (distance < 3 || map->grid[row][col].terrain == TERRAIN_CAVE);
    // The difference from the previous one is that we check if we are not on the cave
    map->grid[row][col].terrain = TERRAIN_DEN;

    // Since we must have a spring, first we check if there is already a spring on the map, if not we add one
    int spring_found = map_find(*map, TERRAIN_SPRING, &row, &col);
    if (spring_found == 0)
    {
        do
        {
            row = rand() % (MAP_SIZE - 2) + 1;
            col = rand() % (MAP_SIZE - 2) + 1;
        } while (map->grid[row][col].terrain == TERRAIN_CAMP || map->grid[row][col].terrain == TERRAIN_CAVE || map->grid[row][col].terrain == TERRAIN_DEN);
        map->grid[row][col].terrain = TERRAIN_SPRING;
    }
}

void map_print(Map map, int castaway_row, int castaway_col)
{
    printf("    ");
    for (int i = 0; i < MAP_SIZE; i++)
    {
        printf("%d ", i);
    }
    printf("\n");
    for (int i = 0; i < MAP_SIZE; i++)
    {
        printf("  %d ", i);
        for (int j = 0; j < MAP_SIZE; j++)
        {
            if (i == castaway_row && j == castaway_col)
            {
                printf("# "); // Print the castaway position
            }
            else if (map.grid[i][j].state == TILE_HIDDEN)
            {
                printf("? "); // Print the unknown tiles
            }
            else
            {
                char symbol;
                int visited = (map.grid[i][j].state == TILE_VISITED);
                switch (map.grid[i][j].terrain)
                {
                case TERRAIN_BEACH:
                    symbol = visited ? 'B' : 'b';
                    break;
                case TERRAIN_FOREST:
                    symbol = visited ? 'F' : 'f';
                    break;
                case TERRAIN_SWAMP:
                    symbol = visited ? 'P' : 'p';
                    break;
                case TERRAIN_HILL:
                    symbol = visited ? 'C' : 'c';
                    break;
                case TERRAIN_SPRING:
                    symbol = visited ? 'O' : 'o';
                    break;
                case TERRAIN_PATH:
                    symbol = visited ? '=' : '-';
                    break;
                case TERRAIN_CAMP:
                    symbol = '@';
                    break;
                case TERRAIN_SHIPWRECK:
                    symbol = visited ? 'R' : 'r';
                    break;
                case TERRAIN_CAVE:
                    symbol = visited ? 'G' : 'g';
                    break;
                case TERRAIN_DEN:
                    symbol = visited ? 'T' : 't';
                    break;
                case TERRAIN_LIGHTHOUSE:
                    symbol = visited ? 'L' : 'l';
                    break;
                default:
                    symbol = '?';
                    break;
                }
                printf("%c ", symbol);
            }
        }
        printf("\n");
    }
    printf("\n");

    printf("Legend:\n"
           "#  Castaway     @  Camp     ?  Hidden\n"
           "TERRAIN          REVEALED      VISITED\n\n"
           "Beach               b             B\n"
           "Forest              f             F\n"
           "Swamp               p             P\n"
           "Hill                c             C\n"
           "Spring              o             O\n"
           "Path                -             =\n"
           "Shipwreck           r             R\n"
           "Coral Cave          g             G\n"
           "Jaguar's Den        t             T\n"
           "Lighthouse          l             L\n");
}

void map_reveal(Map *map, int row, int col)
{
    if (row < 0 || row >= MAP_SIZE || col < 0 || col >= MAP_SIZE)
    {
        return; // Check if the coordinates are within bounds
    }

    if (map->grid[row][col].state == TILE_HIDDEN)
    {
        map->grid[row][col].state = TILE_REVEALED;
    }
}

void map_reveal_all(Map *map)
{
    // The function is wrote like this because if we simply set the state of the tile
    // to revealed, all the tiles the user already visited will be set to revealed,
    // and we want to keep them as visited. we can do this using the function map_reveal,
    // which checks if the tile is hidden before revealing it.
    // We didn't rewrite the "if" function because of the principle "DRY" (Don't Repeat Yourself)
    for (int i = 0; i < MAP_SIZE; i++)
    {
        for (int j = 0; j < MAP_SIZE; j++)
        {
            map_reveal(map, i, j); // Reveal all tiles
        }
    }
}

void map_reveal_around(Map *map, int row, int col)
{
    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            // Exclude the center tile
            if (i != 0 || j != 0)
            {
                map_reveal(map, row + i, col + j); // Reveal the surrounding tiles
            }
        }
    }
}

static void reveal_path_recursive(Map *map, int row, int col, int checked[MAP_SIZE][MAP_SIZE])
{
    if (row < 0 || row >= MAP_SIZE || col < 0 || col >= MAP_SIZE || checked[row][col] == 1 || map->grid[row][col].terrain != TERRAIN_PATH)
    {
        return; // Check if the coordinates are within bounds, if the tile has already been checked, or if it's not a path tile
    }

    checked[row][col] = 1;     // Mark the tile as checked
    map_reveal(map, row, col); // Reveal the tile

    reveal_path_recursive(map, row - 1, col, checked); // Up
    reveal_path_recursive(map, row + 1, col, checked); // Down
    reveal_path_recursive(map, row, col - 1, checked); // Left
    reveal_path_recursive(map, row, col + 1, checked); // Right
}

void map_reveal_path(Map *map, int row, int col)
{
    int checked[MAP_SIZE][MAP_SIZE] = {0}; // Array to keep track of checked tiles

    reveal_path_recursive(map, row, col, checked);
}