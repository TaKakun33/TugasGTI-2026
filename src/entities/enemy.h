#pragma once

#include "core/game_config.h"
#include "entities/player.h"
#include "world/game_map.h"

// high-level ai state for one enemy entity
enum class EnemyState {
    idle,
    chase,
    attack,
    dead
};

// represents a single billboard enemy with ai, health, shadow, and death fade
class Enemy {
private:
    // world position on the x/z plane
    float position_x;
    float position_z;
    // remaining health points
    int health_points;
    // current behavior state
    EnemyState state;
    // seconds left before another melee attack
    float attack_cooldown;
    // elapsed death animation timer
    float death_timer;
    // white/red hit flash timer after getting shot
    float hit_flash_timer;

public:
    // constructor
    Enemy();

    // lifecycle and simulation methods
    void spawnAt(float world_x, float world_z);
    void update(const GameMap &game_map, Player &player, float delta_time);
    void applySeparation(const GameMap &game_map, float offset_x, float offset_z);
    void takeDamage(int amount);

    // query methods
    bool isAlive() const;
    EnemyState getState() const;
    float getX() const;
    float getZ() const;
    float distanceSquaredTo(float world_x, float world_z) const;

    // rendering methods
    void drawShadow(const Player &player) const;
    void drawBillboard(const Player &player, GLuint texture_id) const;
};
