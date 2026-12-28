#pragma once

#include "core/game_config.h"
#include "entities/player.h"
#include "rendering/texture_manager.h"
#include "world/game_map.h"

// renders the 3d camera view, subdivided floor and ceiling, and maze walls
class WorldRenderer {
private:
    // private helper
    void drawWallCube(const GameMap &game_map, int cell_x, int cell_z) const;

public:
    // camera and world rendering methods
    void applyCamera(const Player &player, int window_width, int window_height) const;
    void drawFloorAndCeiling(const GameMap &game_map, const TextureManager &texture_manager) const;
    void drawMaze(const GameMap &game_map, const TextureManager &texture_manager) const;
};
