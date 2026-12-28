#include "world/game_map.h"

// constructor

// GameMap::GameMap()
// └── initializes the grid with solid walls before the first generate call
GameMap::GameMap() : grid{} {
    for (int cell_z = 0; cell_z < map_height; cell_z++) {
        for (int cell_x = 0; cell_x < map_width; cell_x++) {
            // start safely closed everywhere
            grid[cell_z][cell_x] = 1;
        }
    }
}

// generation method

// void GameMap::generate()
// └── asks the map generator to build a fresh connected maze
void GameMap::generate() {
    generator.generate(grid);
}

// query methods

// bool GameMap::isWall(int cell_x, int cell_z) const
// └── returns true if the cell is out of bounds or contains a wall
bool GameMap::isWall(int cell_x, int cell_z) const {
    // treat anything outside the map as solid
    if (cell_x < 0 || cell_x >= map_width || cell_z < 0 || cell_z >= map_height) {
        return true;
    }

    return grid[cell_z][cell_x] != 0;
}

// int GameMap::worldToCell(float world_coordinate) const
// └── converts a world position to its grid index using floor rounding
int GameMap::worldToCell(float world_coordinate) const {
    // use floor so negative values round down instead of truncating toward zero
    return static_cast<int>(std::floor(world_coordinate / cell_size));
}

// bool GameMap::canStandAt(float world_x, float world_z, float radius) const
// └── checks all four corners of a bounding box against map walls
bool GameMap::canStandAt(float world_x, float world_z, float radius) const {
    return !isWall(worldToCell(world_x - radius), worldToCell(world_z - radius))
        && !isWall(worldToCell(world_x + radius), worldToCell(world_z - radius))
        && !isWall(worldToCell(world_x - radius), worldToCell(world_z + radius))
        && !isWall(worldToCell(world_x + radius), worldToCell(world_z + radius));
}

// bool GameMap::hasLineOfSight(float start_x, float start_z, float end_x, float end_z) const
// └── marches along a segment and returns false if any wall blocks the view
bool GameMap::hasLineOfSight(float start_x, float start_z, float end_x, float end_z) const {
    // compute direction vector and total length
    float delta_x = end_x - start_x;
    float delta_z = end_z - start_z;
    float distance = std::sqrt(delta_x * delta_x + delta_z * delta_z);

    // sample at quarter-cell increments so thin corners are not skipped
    int step_count = static_cast<int>(distance / (cell_size * 0.25f)) + 1;
    for (int step = 1; step < step_count; step++) {
        float ratio = static_cast<float>(step) / static_cast<float>(step_count);
        float sample_x = start_x + delta_x * ratio;
        float sample_z = start_z + delta_z * ratio;

        if (isWall(worldToCell(sample_x), worldToCell(sample_z))) {
            return false;
        }
    }

    return true;
}
