#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <queue>
#include <set>
#include <utility>

#include "core/game_config.h"
#include "core/input_state.h"
#include "entities/enemy.h"
#include "entities/enemy_manager.h"
#include "entities/lantern.h"
#include "entities/player.h"
#include "entities/weapon.h"
#include "world/game_map.h"

// void testMapGenerationStress()
// └── tests 100 random bsp maps for borders, spawn room, and 100% reachability
static void testMapGenerationStress() {
    GameMap game_map;

    for (int seed = 1; seed <= 100; seed++) {
        std::srand(static_cast<unsigned int>(seed));
        game_map.generate();

        // outer borders must all be solid walls
        for (int cell_x = 0; cell_x < map_width; cell_x++) {
            assert(game_map.isWall(cell_x, 0));
            assert(game_map.isWall(cell_x, map_height - 1));
        }
        for (int cell_z = 0; cell_z < map_height; cell_z++) {
            assert(game_map.isWall(0, cell_z));
            assert(game_map.isWall(map_width - 1, cell_z));
        }

        // spawn room (1,1)..(2,2) must always be open
        assert(!game_map.isWall(1, 1));
        assert(!game_map.isWall(2, 1));
        assert(!game_map.isWall(1, 2));
        assert(!game_map.isWall(2, 2));

        // bfs from spawn must reach every open tile in the map
        bool visited[map_height][map_width] = {};
        std::queue<std::pair<int, int>> queue;
        queue.push({1, 1});
        visited[1][1] = true;

        const int step_x[4] = {1, -1, 0, 0};
        const int step_z[4] = {0, 0, 1, -1};
        int reachable_count = 1;

        while (!queue.empty()) {
            auto current = queue.front();
            queue.pop();
            for (int direction = 0; direction < 4; direction++) {
                int next_x = current.first + step_x[direction];
                int next_z = current.second + step_z[direction];
                if (next_x < 0 || next_x >= map_width || next_z < 0 || next_z >= map_height) {
                    continue;
                }
                if (game_map.isWall(next_x, next_z) || visited[next_z][next_x]) {
                    continue;
                }
                visited[next_z][next_x] = true;
                queue.push({next_x, next_z});
                reachable_count++;
            }
        }

        int total_open_count = 0;
        for (int cell_z = 0; cell_z < map_height; cell_z++) {
            for (int cell_x = 0; cell_x < map_width; cell_x++) {
                if (!game_map.isWall(cell_x, cell_z)) {
                    total_open_count++;
                }
            }
        }

        assert(reachable_count == total_open_count);
    }

    std::printf("[PASS] testMapGenerationStress (100 seeds)\n");
}

// void testGameMapQueries()
// └── verifies worldToCell floor rounding, canStandAt, and hasLineOfSight
static void testGameMapQueries() {
    std::srand(42);
    GameMap game_map;
    game_map.generate();

    assert(game_map.worldToCell(-0.1f) == -1);
    assert(game_map.worldToCell(-cell_size - 0.01f) == -2);
    assert(game_map.worldToCell(0.0f) == 0);
    assert(game_map.worldToCell(cell_size * 1.5f) == 1);

    assert(game_map.canStandAt(1.5f * cell_size, 1.5f * cell_size, player_collision_radius));
    assert(!game_map.canStandAt(0.5f * cell_size, 0.5f * cell_size, player_collision_radius));
    assert(!game_map.canStandAt(-2.0f, -2.0f, player_collision_radius));

    assert(game_map.hasLineOfSight(1.2f * cell_size, 1.2f * cell_size, 2.8f * cell_size, 2.8f * cell_size));
    assert(!game_map.hasLineOfSight(1.5f * cell_size, 1.5f * cell_size, 0.2f * cell_size, 1.5f * cell_size));

    std::printf("[PASS] testGameMapQueries\n");
}

// void testPlayerMovementAndLook()
// └── verifies wasd strafing, normalized diagonal speed, yaw wrap, pitch clamp, bob, and damage
static void testPlayerMovementAndLook() {
    std::srand(7);
    GameMap game_map;
    game_map.generate();

    InputState input;
    Player player;
    player.reset();
    float start_x = player.getX();
    float start_z = player.getZ();
    float delta_time = 0.016f;

    input.setMoveForward(true);
    player.update(input, game_map, delta_time);
    assert(std::fabs(player.getX() - start_x) < 0.01f);
    assert(player.getZ() > start_z);
    assert(player.getWalkBobAmount() > 0.0f);

    // strafe right (d) at yaw 90 moves along negative x
    player.reset();
    input.clearAll();
    input.setMoveRight(true);
    player.update(input, game_map, delta_time);
    assert(player.getX() < start_x);
    assert(std::fabs(player.getZ() - start_z) < 0.01f);

    // strafe left (a) at yaw 90 moves along positive x
    player.reset();
    input.clearAll();
    input.setMoveLeft(true);
    player.update(input, game_map, delta_time);
    assert(player.getX() > start_x);
    assert(std::fabs(player.getZ() - start_z) < 0.01f);

    // diagonal movement speed must match straight movement speed
    player.reset();
    input.clearAll();
    input.setMoveForward(true);
    input.setMoveLeft(true);
    player.update(input, game_map, delta_time);
    float diagonal_step = std::hypot(player.getX() - start_x, player.getZ() - start_z);
    assert(std::fabs(diagonal_step - player_move_speed * delta_time) < 0.001f);

    // yaw wrap and pitch clamp
    player.reset();
    player.rotateLook(-100.0f, 999.0f);
    assert(std::fabs(player.getYawAngle() - 350.0f) < 0.001f);
    assert(std::fabs(player.getPitchAngle() - max_pitch_angle) < 0.001f);
    player.rotateLook(20.0f, -999.0f);
    assert(std::fabs(player.getYawAngle() - 10.0f) < 0.001f);
    assert(std::fabs(player.getPitchAngle() + max_pitch_angle) < 0.001f);

    // diagonal wall push stays inside bounds
    player.reset();
    player.rotateLook(45.0f, 0.0f);
    input.clearAll();
    input.setMoveForward(true);
    for (int step = 0; step < 60; step++) {
        player.update(input, game_map, delta_time);
    }
    assert(player.getX() >= cell_size + player_collision_radius - 0.01f);
    assert(game_map.canStandAt(player.getX(), player.getZ(), player_collision_radius));

    // damage clamping and delta_time flash decay
    player.takeDamage(2);
    assert(player.getHealth() == player_max_health - 2);
    assert(player.getDamageFlash() == 1.0f);
    for (int step = 0; step < 40; step++) {
        player.updateDamageFlash(delta_time);
    }
    assert(player.getDamageFlash() == 0.0f);

    player.takeDamage(999);
    assert(player.getHealth() == 0);
    assert(player.isDead());

    std::printf("[PASS] testPlayerMovementAndLook\n");
}

// void testWeaponDeltaTime()
// └── verifies tryFire, muzzle flash duration, and delta_time cooldown
static void testWeaponDeltaTime() {
    Weapon weapon;
    assert(weapon.tryFire());
    assert(weapon.isFiring());
    assert(weapon.isMuzzleFlashActive());
    assert(!weapon.tryFire());

    weapon.update(muzzle_flash_duration + 0.01f);
    assert(!weapon.isMuzzleFlashActive());
    assert(!weapon.tryFire());

    weapon.update(gun_cooldown_duration);
    assert(!weapon.isFiring());
    assert(weapon.tryFire());

    std::printf("[PASS] testWeaponDeltaTime\n");
}

// void testEnemyAndManager3D()
// └── verifies unique spawning, ai transitions, attack cooldown, and death state
static void testEnemyAndManager3D() {
    std::srand(123);
    GameMap game_map;
    game_map.generate();

    Player player;
    player.reset();

    EnemyManager manager;
    manager.spawnEnemies(game_map, player);

    assert(manager.countTotal() > 0);
    assert(manager.countAlive() == manager.countTotal());

    std::set<std::pair<int, int>> seen_cells;
    float min_distance = 5.0f * cell_size;
    for (const Enemy &enemy : manager.getEnemies()) {
        int cell_x = game_map.worldToCell(enemy.getX());
        int cell_z = game_map.worldToCell(enemy.getZ());
        assert(!game_map.isWall(cell_x, cell_z));
        assert(seen_cells.find({cell_x, cell_z}) == seen_cells.end());
        seen_cells.insert({cell_x, cell_z});

        float delta_x = enemy.getX() - player.getX();
        float delta_z = enemy.getZ() - player.getZ();
        float distance = std::sqrt(delta_x * delta_x + delta_z * delta_z);
        assert(distance >= min_distance - 0.001f);
    }

    // verify ai transitions with delta_time
    Enemy test_enemy;
    test_enemy.spawnAt(player.getX(), player.getZ() + 2.0f);
    assert(test_enemy.getState() == EnemyState::idle);
    test_enemy.update(game_map, player, 0.016f);
    assert(test_enemy.getState() == EnemyState::chase);

    // attack range and cooldown
    test_enemy.spawnAt(player.getX(), player.getZ() + 0.3f);
    int health_before = player.getHealth();
    test_enemy.update(game_map, player, 0.016f);
    assert(test_enemy.getState() == EnemyState::attack);
    assert(player.getHealth() == health_before - 1);
    test_enemy.update(game_map, player, 0.016f);
    assert(player.getHealth() == health_before - 1);

    // take enough damage to die
    for (int hit = 0; hit < enemy_max_health; hit++) {
        test_enemy.takeDamage(1);
    }
    assert(!test_enemy.isAlive());
    assert(test_enemy.getState() == EnemyState::dead);

    std::printf("[PASS] testEnemyAndManager3D\n");
}

// int main()
// └── runs all automated logic and stress tests
int main() {
    testMapGenerationStress();
    testGameMapQueries();
    testPlayerMovementAndLook();
    testWeaponDeltaTime();
    testEnemyAndManager3D();
    std::printf("ALL TESTS PASSED\n");
    return 0;
}
