#pragma once

#include <vector>

#include "core/game_config.h"
#include "entities/enemy.h"
#include "entities/lantern.h"
#include "entities/player.h"
#include "world/game_map.h"

// owns and coordinates all enemy instances in the current level
class EnemyManager {
private:
    // container holding all enemy slots for the map
    std::vector<Enemy> enemies;

public:
    // constructor
    EnemyManager();

    // lifecycle and combat methods
    void spawnEnemies(const GameMap &game_map, const Player &player);
    void updateAll(const GameMap &game_map, Player &player, float delta_time);
    bool processShot(const Player &player, const GameMap &game_map);

    // rendering and query methods
    void drawAll(const Player &player, const Lantern &lantern, GLuint enemy_texture) const;
    int countAlive() const;
    int countTotal() const;
    const std::vector<Enemy> &getEnemies() const;
};
