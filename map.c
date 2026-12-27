#include <stdio.h>
#include <stdlib.h>
#include "map.h"
#include "utils.h"

int map_find(Map map, Terrain terrain, int *row, int *col){
    for (int i = 0; i < MAP_SIZE; i++){
        for (int j = 0; j < MAP_SIZE; j++){
            if(map.grid[i][j].terrain == terrain){
                *row = i;
                *col = j;
                return 1; // Found the terrain
            }
        }

    }
    return 0; // Terrain not found
}

void map_generate(Map *map){
      
    // Random generation of the map
    for(int i = 0; i < MAP_SIZE; i++){
        for(int j = 0; j < MAP_SIZE; j++){
            map->grid[i][j].state = TILE_HIDDEN; // All tiles are initialized as hidden
            if(i == 0 || i == MAP_SIZE - 1 || j == 0 || j == MAP_SIZE - 1){
                map->grid[i][j].terrain = TERRAIN_BEACH; // if tile is in the border then set it as beach
            } else {
                int dice = utils_roll_die();
                switch (dice) {
                    case 1:
                    case 2: map->grid[i][j].terrain = TERRAIN_FOREST; break;
                    case 3: map->grid[i][j].terrain = TERRAIN_SWAMP; break;
                    case 4: map->grid[i][j].terrain = TERRAIN_HILL; break;
                    case 5: map->grid[i][j].terrain = TERRAIN_SPRING; break;
                    case 6: map->grid[i][j].terrain = TERRAIN_PATH; break;
                }
            }
        }
    }

    // Setting the camp position
    map->grid[MAP_CAMP_ROW][MAP_CAMP_COL].terrain = TERRAIN_CAMP; // Set the camp position
    map->grid[MAP_CAMP_ROW][MAP_CAMP_COL].state = TILE_VISITED; // Reveal the camp tile

    // Setting the position of the shipwreck and lighthouse on the beach
    int row, col;
    do{
        row = rand() % MAP_SIZE;
        col = rand() % MAP_SIZE;
    } while(map->grid[row][col].terrain != TERRAIN_BEACH);
    map->grid[row][col].terrain = TERRAIN_SHIPWRECK; // Set the shipwreck position

    do{
        row = rand() % MAP_SIZE;
        col = rand() % MAP_SIZE;
    } while(map->grid[row][col].terrain != TERRAIN_BEACH);
    map->grid[row][col].terrain = TERRAIN_LIGHTHOUSE; // Set the lighthouse position

    // Setting the position of the cave and den inside the island
    int distance;
    do{
        row = rand() % (MAP_SIZE - 2) + 1;
        col = rand() % (MAP_SIZE - 2) + 1;
        distance = abs(row - MAP_CAMP_ROW) + abs(col - MAP_CAMP_COL);
    } while (distance < 3);
    map->grid[row][col].terrain = TERRAIN_CAVE; // Set the cave position
    
    do{
        row = rand() % (MAP_SIZE - 2)+1;
        col = rand() % (MAP_SIZE - 2)+1;
        distance = abs(row - MAP_CAMP_ROW) +abs(col - MAP_CAMP_COL);
    } while (distance < 3 || map->grid[row][col].terrain == TERRAIN_CAVE); 
    // The difference from the previous one is that we check if we are not on the cave
    map->grid[row][col].terrain = TERRAIN_DEN; // Set the den position

    // Since we must have a spring, first we check if there is already a spring on the map, if not we add one
    int spring_found = map_find(*map, TERRAIN_SPRING, &row, &col);
    if(spring_found == 0){
        do{
            row = rand() % (MAP_SIZE - 2)+1;
            col = rand() % (MAP_SIZE - 2)+1;
        } while (map->grid[row][col].terrain == TERRAIN_CAMP 
            || map->grid[row][col].terrain == TERRAIN_CAVE 
            || map->grid[row][col].terrain == TERRAIN_DEN); 
        map->grid[row][col].terrain = TERRAIN_SPRING; // Set the spring position
    }

}
