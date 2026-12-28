#pragma once

#include "core/game_config.h"
#include "world/map_generator.h"

// owns the active maze grid and provides collision and sight queries
class GameMap {
private:
    // 2d grid where 1 is wall and 0 is open floor
    int grid[map_height][map_width];
    // helper object that builds each new maze
    MapGenerator generator;

public:
    // constructor
    GameMap();

    // generation method
    void generate();

    // query methods
    bool isWall(int cell_x, int cell_z) const;
    int worldToCell(float world_coordinate) const;
    bool canStandAt(float world_x, float world_z, float radius) const;
    bool hasLineOfSight(float start_x, float start_z, float end_x, float end_z) const;
};
