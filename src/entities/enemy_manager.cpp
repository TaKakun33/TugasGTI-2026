#include "entities/enemy_manager.h"

// constructor

// EnemyManager::EnemyManager()
// └── starts with an empty enemy list until spawnEnemies runs
EnemyManager::EnemyManager() {
    enemies.reserve(max_enemy_count);
}

// lifecycle and combat methods

// void EnemyManager::spawnEnemies(const GameMap &game_map, const Player &player)
// └── spawns unique enemies on open floor cells far enough from the player start
void EnemyManager::spawnEnemies(const GameMap &game_map, const Player &player) {
    // clear old enemies so countTotal reflects only actually spawned ones
    enemies.clear();

    // track which grid cells already have an enemy to prevent stacking
    bool occupied[map_height][map_width] = {};

    float min_distance_from_spawn = 5.0f * cell_size;
    int attempt_count = 0;
    int max_attempts = 20000;

    while (static_cast<int>(enemies.size()) < max_enemy_count && attempt_count < max_attempts) {
        attempt_count++;
        int cell_x = 1 + std::rand() % (map_width - 2);
        int cell_z = 1 + std::rand() % (map_height - 2);

        // skip wall cells or cells already occupied by another enemy
        if (game_map.isWall(cell_x, cell_z) || occupied[cell_z][cell_x]) {
            continue;
        }

        // place enemy at the center of the open cell
        float world_x = (static_cast<float>(cell_x) + 0.5f) * cell_size;
        float world_z = (static_cast<float>(cell_z) + 0.5f) * cell_size;

        // avoid spawning right on top of the player
        float delta_x = world_x - player.getX();
        float delta_z = world_z - player.getZ();
        float distance = std::sqrt(delta_x * delta_x + delta_z * delta_z);
        if (distance < min_distance_from_spawn) {
            continue;
        }

        Enemy new_enemy;
        new_enemy.spawnAt(world_x, world_z);
        enemies.push_back(new_enemy);
        occupied[cell_z][cell_x] = true;
    }
}

// void EnemyManager::updateAll(const GameMap &game_map, Player &player, float delta_time)
// └── updates ai behavior for every enemy slot and separates overlapping neighbors
void EnemyManager::updateAll(const GameMap &game_map, Player &player, float delta_time) {
    for (Enemy &enemy : enemies) {
        enemy.update(game_map, player, delta_time);
    }

    // push living enemies apart so they do not merge into a single billboard
    float min_spacing = enemy_collision_radius * 2.4f;
    float separation_speed = 3.0f * delta_time;

    for (size_t first = 0; first < enemies.size(); first++) {
        if (!enemies[first].isAlive()) {
            continue;
        }
        for (size_t second = first + 1; second < enemies.size(); second++) {
            if (!enemies[second].isAlive()) {
                continue;
            }
            float delta_x = enemies[first].getX() - enemies[second].getX();
            float delta_z = enemies[first].getZ() - enemies[second].getZ();
            float distance = std::sqrt(delta_x * delta_x + delta_z * delta_z);
            if (distance < min_spacing && distance > 0.001f) {
                float overlap = (min_spacing - distance) / min_spacing;
                float push_x = (delta_x / distance) * overlap * separation_speed;
                float push_z = (delta_z / distance) * overlap * separation_speed;
                enemies[first].applySeparation(game_map, push_x, push_z);
                enemies[second].applySeparation(game_map, -push_x, -push_z);
            }
        }
    }
}

// bool EnemyManager::processShot(const Player &player, const GameMap &game_map)
// └── runs 3d ray-cylinder hitscan using yaw and pitch and returns true on hit
bool EnemyManager::processShot(const Player &player, const GameMap &game_map) {
    float yaw_radians = degreesToRadians(player.getYawAngle());
    float pitch_radians = degreesToRadians(player.getPitchAngle());
    float cos_pitch = std::cos(pitch_radians);

    // 3d view ray unit direction matching the crosshair
    float ray_dir_x = std::cos(yaw_radians) * cos_pitch;
    float ray_dir_y = std::sin(pitch_radians);
    float ray_dir_z = std::sin(yaw_radians) * cos_pitch;

    float horizontal_length = std::sqrt(ray_dir_x * ray_dir_x + ray_dir_z * ray_dir_z);
    float flat_dir_x = horizontal_length > 0.001f ? ray_dir_x / horizontal_length : std::cos(yaw_radians);
    float flat_dir_z = horizontal_length > 0.001f ? ray_dir_z / horizontal_length : std::sin(yaw_radians);

    float enemy_hit_radius = 0.6f;
    float enemy_top_y = wall_height * 0.95f;
    int closest_index = -1;
    float closest_distance = enemy_sight_range + 1.0f;

    for (size_t index = 0; index < enemies.size(); index++) {
        const Enemy &enemy = enemies[index];
        if (!enemy.isAlive()) {
            continue;
        }

        float delta_x = enemy.getX() - player.getX();
        float delta_z = enemy.getZ() - player.getZ();
        float flat_distance = std::sqrt(delta_x * delta_x + delta_z * delta_z);

        // guard against division by zero if an enemy overlaps the camera
        if (flat_distance < 0.001f) {
            if (flat_distance < closest_distance) {
                closest_distance = flat_distance;
                closest_index = static_cast<int>(index);
            }
            continue;
        }

        // ignore targets beyond weapon sight range or behind an earlier candidate
        if (flat_distance > enemy_sight_range || flat_distance >= closest_distance) {
            continue;
        }

        // project enemy position onto the horizontal aim ray
        float forward_proj = delta_x * flat_dir_x + delta_z * flat_dir_z;
        if (forward_proj <= 0.0f) {
            continue;
        }

        // perpendicular horizontal distance from ray to enemy center
        float perp_x = delta_x - flat_dir_x * forward_proj;
        float perp_z = delta_z - flat_dir_z * forward_proj;
        float perp_distance = std::sqrt(perp_x * perp_x + perp_z * perp_z);
        if (perp_distance > enemy_hit_radius) {
            continue;
        }

        // check ray height at the enemy distance against enemy body height [0, enemy_top_y]
        float ray_t = horizontal_length > 0.001f ? forward_proj / horizontal_length : forward_proj;
        float hit_y = player.getY() + ray_dir_y * ray_t;
        if (hit_y < 0.0f || hit_y > enemy_top_y) {
            continue;
        }

        // verify no wall blocks the bullet
        if (!game_map.hasLineOfSight(player.getX(), player.getZ(), enemy.getX(), enemy.getZ())) {
            continue;
        }

        closest_distance = flat_distance;
        closest_index = static_cast<int>(index);
    }

    // damage only the single closest valid hit
    if (closest_index >= 0) {
        enemies[closest_index].takeDamage(1);
        return true;
    }
    return false;
}

// rendering and query methods

// void EnemyManager::drawAll(const Player &player, const Lantern &lantern, GLuint enemy_texture) const
// └── sorts enemies back-to-front, draws shadows when lit, then draws billboards
void EnemyManager::drawAll(const Player &player, const Lantern &lantern, GLuint enemy_texture) const {
    // build index list sorted farthest-first for clean alpha blending
    std::vector<size_t> draw_order(enemies.size());
    for (size_t index = 0; index < enemies.size(); index++) {
        draw_order[index] = index;
    }

    std::sort(draw_order.begin(), draw_order.end(), [&](size_t first_index, size_t second_index) {
        float first_distance = enemies[first_index].distanceSquaredTo(player.getX(), player.getZ());
        float second_distance = enemies[second_index].distanceSquaredTo(player.getX(), player.getZ());
        return first_distance > second_distance;
    });

    // draw planar shadows on the floor when the lantern is active
    if (lantern.isEnabled()) {
        for (size_t index : draw_order) {
            enemies[index].drawShadow(player);
        }
    }

    // draw camera-facing enemy billboards in sorted order
    for (size_t index : draw_order) {
        enemies[index].drawBillboard(player, enemy_texture);
    }
}

// int EnemyManager::countAlive() const
// └── counts how many enemies are still alive
int EnemyManager::countAlive() const {
    int alive_count = 0;
    for (const Enemy &enemy : enemies) {
        if (enemy.isAlive()) {
            alive_count++;
        }
    }
    return alive_count;
}

// int EnemyManager::countTotal() const
// └── returns the total number of enemies spawned in the current level
int EnemyManager::countTotal() const {
    return static_cast<int>(enemies.size());
}

// const std::vector<Enemy> &EnemyManager::getEnemies() const
// └── provides read-only access to the enemy list for the minimap
const std::vector<Enemy> &EnemyManager::getEnemies() const {
    return enemies;
}
