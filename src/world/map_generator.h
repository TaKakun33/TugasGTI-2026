#pragma once

#include "core/game_config.h"
#include "world/bsp_node.h"

// generates connected dungeon layouts using binary space partitioning
class MapGenerator {
private:
    // minimum partition size before stopping splits
    static constexpr int minimum_region_size = 5;
    // minimum carved room dimension in cells
    static constexpr int minimum_room_size = 3;
    // recursion depth for splitting the map
    static constexpr int bsp_split_depth = 4;

    // private helpers
    void splitNode(BspNode *node, int remaining_depth) const;
    void carveRooms(BspNode *node, int grid[map_height][map_width]) const;
    bool findRoom(const BspNode *node, RoomBounds &out_room) const;
    void carveCorridor(int grid[map_height][map_width], int start_x, int start_z, int end_x, int end_z) const;
    void connectRooms(const BspNode *node, int grid[map_height][map_width]) const;
    void floodFill(const int grid[map_height][map_width], int start_x, int start_z, bool visited[map_height][map_width]) const;
    void ensureConnectivity(int grid[map_height][map_width]) const;
    void sealOuterBorders(int grid[map_height][map_width]) const;

public:
    // generation entry point
    void generate(int grid[map_height][map_width]) const;
};
