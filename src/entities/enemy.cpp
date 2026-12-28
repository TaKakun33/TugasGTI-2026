#include "entities/enemy.h"

// constructor

// Enemy::Enemy()
// └── creates an inactive dead enemy until spawned by EnemyManager
Enemy::Enemy()
    : position_x(-999.0f),
      position_z(-999.0f),
      health_points(0),
      state(EnemyState::dead),
      attack_cooldown(0.0f),
      death_timer(999.0f),
      hit_flash_timer(0.0f) {
}

// lifecycle and simulation methods

// void Enemy::spawnAt(float world_x, float world_z)
// └── places this enemy alive at the given coordinates with full health
void Enemy::spawnAt(float world_x, float world_z) {
    position_x = world_x;
    position_z = world_z;
    health_points = enemy_max_health;
    state = EnemyState::idle;
    attack_cooldown = 0.0f;
    death_timer = 0.0f;
    hit_flash_timer = 0.0f;
}

// void Enemy::update(const GameMap &game_map, Player &player, float delta_time)
// └── runs sight check, chasing with wall sliding, melee attack, and death timer
void Enemy::update(const GameMap &game_map, Player &player, float delta_time) {
    // advance death fade timer when already defeated
    if (state == EnemyState::dead) {
        death_timer += delta_time;
        return;
    }

    // decay hit flash and attack cooldown timers
    if (hit_flash_timer > 0.0f) {
        hit_flash_timer -= enemy_flash_decay * delta_time;
        if (hit_flash_timer < 0.0f) {
            hit_flash_timer = 0.0f;
        }
    }
    if (attack_cooldown > 0.0f) {
        attack_cooldown -= delta_time;
        if (attack_cooldown < 0.0f) {
            attack_cooldown = 0.0f;
        }
    }

    // compute vector and distance toward the player
    float delta_x = player.getX() - position_x;
    float delta_z = player.getZ() - position_z;
    float distance = std::sqrt(delta_x * delta_x + delta_z * delta_z);

    // stay idle if out of range or blocked by a wall
    if (distance >= enemy_sight_range || !game_map.hasLineOfSight(position_x, position_z, player.getX(), player.getZ())) {
        state = EnemyState::idle;
        return;
    }

    // attack when close enough to strike the player
    if (distance < enemy_attack_range) {
        state = EnemyState::attack;
        if (attack_cooldown <= 0.0f) {
            player.takeDamage(1);
            attack_cooldown = enemy_attack_cooldown;
        }
        return;
    }

    // otherwise chase the player with safe normalization
    state = EnemyState::chase;
    if (distance < 0.001f) {
        return;
    }

    float step_distance = enemy_move_speed * delta_time;
    float step_x = (delta_x / distance) * step_distance;
    float step_z = (delta_z / distance) * step_distance;

    // slide along x axis independently against walls
    float candidate_x = position_x + step_x;
    if (game_map.canStandAt(candidate_x, position_z, enemy_collision_radius)) {
        position_x = candidate_x;
    }

    // slide along z axis independently against walls
    float candidate_z = position_z + step_z;
    if (game_map.canStandAt(position_x, candidate_z, enemy_collision_radius)) {
        position_z = candidate_z;
    }
}

// void Enemy::applySeparation(const GameMap &game_map, float offset_x, float offset_z)
// └── nudges this enemy away from neighbors while respecting walls
void Enemy::applySeparation(const GameMap &game_map, float offset_x, float offset_z) {
    if (state == EnemyState::dead) {
        return;
    }

    float candidate_x = position_x + offset_x;
    if (game_map.canStandAt(candidate_x, position_z, enemy_collision_radius)) {
        position_x = candidate_x;
    }

    float candidate_z = position_z + offset_z;
    if (game_map.canStandAt(position_x, candidate_z, enemy_collision_radius)) {
        position_z = candidate_z;
    }
}

// void Enemy::takeDamage(int amount)
// └── subtracts health, flashes the sprite, and transitions to dead at zero
void Enemy::takeDamage(int amount) {
    if (state == EnemyState::dead || amount <= 0) {
        return;
    }

    health_points -= amount;
    hit_flash_timer = 1.0f;

    if (health_points <= 0) {
        health_points = 0;
        state = EnemyState::dead;
        death_timer = 0.0f;
    }
}

// query methods

// bool Enemy::isAlive() const
// └── returns true when this enemy has not been killed
bool Enemy::isAlive() const {
    return state != EnemyState::dead;
}

// EnemyState Enemy::getState() const
// └── returns the current ai state of this enemy
EnemyState Enemy::getState() const {
    return state;
}

// float Enemy::getX() const
// └── returns the enemy world x position
float Enemy::getX() const {
    return position_x;
}

// float Enemy::getZ() const
// └── returns the enemy world z position
float Enemy::getZ() const {
    return position_z;
}

// float Enemy::distanceSquaredTo(float world_x, float world_z) const
// └── returns squared horizontal distance to a point for fast sorting
float Enemy::distanceSquaredTo(float world_x, float world_z) const {
    float delta_x = world_x - position_x;
    float delta_z = world_z - position_z;
    return delta_x * delta_x + delta_z * delta_z;
}

// rendering methods

// void Enemy::drawShadow(const Player &player) const
// └── projects a planar shadow quad onto the floor from the player lantern position
void Enemy::drawShadow(const Player &player) const {
    if (state == EnemyState::dead) {
        return;
    }

    float delta_x = player.getX() - position_x;
    float delta_z = player.getZ() - position_z;
    float distance = std::sqrt(delta_x * delta_x + delta_z * delta_z);
    if (distance < 0.01f) {
        return;
    }

    // perpendicular right vector to match the billboard orientation
    float right_x = -delta_z / distance;
    float right_z = delta_x / distance;
    float half_width = 0.45f;
    // keep the light strictly above the sprite top so shadows never collapse to a line
    float sprite_top_y = wall_height * 0.85f;
    float light_x = player.getX();
    float light_y = wall_height * 1.15f;
    float light_z = player.getZ();
    float floor_y = 0.01f;
    float max_shadow_stretch = cell_size * 2.5f;

    float corner_x[4] = {
        position_x - right_x * half_width,
        position_x + right_x * half_width,
        position_x + right_x * half_width,
        position_x - right_x * half_width
    };
    float corner_y[4] = {0.02f, 0.02f, sprite_top_y, sprite_top_y};
    float corner_z[4] = {
        position_z - right_z * half_width,
        position_z + right_z * half_width,
        position_z + right_z * half_width,
        position_z - right_z * half_width
    };

    float projected_x[4];
    float projected_z[4];
    for (int index = 0; index < 4; index++) {
        float vector_x = corner_x[index] - light_x;
        float vector_y = corner_y[index] - light_y;
        float vector_z = corner_z[index] - light_z;
        if (std::fabs(vector_y) < 0.001f) {
            projected_x[index] = corner_x[index];
            projected_z[index] = corner_z[index];
            continue;
        }
        float ratio = (floor_y - light_y) / vector_y;
        float target_x = light_x + ratio * vector_x;
        float target_z = light_z + ratio * vector_z;

        // clamp how far shadow corners can stretch away from the enemy
        float offset_x = target_x - position_x;
        float offset_z = target_z - position_z;
        float stretch = std::sqrt(offset_x * offset_x + offset_z * offset_z);
        if (stretch > max_shadow_stretch) {
            float clamp_scale = max_shadow_stretch / stretch;
            target_x = position_x + offset_x * clamp_scale;
            target_z = position_z + offset_z * clamp_scale;
        }

        projected_x[index] = target_x;
        projected_z[index] = target_z;
    }

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.0f, 0.0f, 0.0f, 0.35f);
    glBegin(GL_QUADS);
    for (int index = 0; index < 4; index++) {
        glVertex3f(projected_x[index], floor_y, projected_z[index]);
    }
    glEnd();

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

// void Enemy::drawBillboard(const Player &player, GLuint texture_id) const
// └── draws the camera-facing enemy sprite, death collapse fade, and floating hp bar
void Enemy::drawBillboard(const Player &player, GLuint texture_id) const {
    // skip drawing once the death fade has fully finished
    if (state == EnemyState::dead && death_timer > enemy_death_duration) {
        return;
    }

    float delta_x = player.getX() - position_x;
    float delta_z = player.getZ() - position_z;
    float distance = std::sqrt(delta_x * delta_x + delta_z * delta_z);
    if (distance < 0.01f) {
        return;
    }

    // right vector perpendicular to the direction toward the camera
    float right_x = -delta_z / distance;
    float right_z = delta_x / distance;
    float top_y = wall_height * 0.95f;
    float bottom_y = 0.02f;
    float half_width = 0.45f;

    // flatten the sprite above the floor so the fade-out stays visible
    if (state == EnemyState::dead) {
        float collapse = std::fmin(death_timer, 1.0f);
        top_y = 0.25f + (wall_height * 0.95f - 0.25f) * (1.0f - collapse);
        bottom_y = 0.02f;
        half_width = 0.45f + death_timer * 0.3f;
    }

    float left_x = position_x - right_x * half_width;
    float left_z = position_z - right_z * half_width;
    float right_corner_x = position_x + right_x * half_width;
    float right_corner_z = position_z + right_z * half_width;

    // fade alpha smoothly from 1.0 to 0.0 between death_timer 1.0 and 1.5
    float alpha = 1.0f;
    if (state == EnemyState::dead && death_timer > 1.0f) {
        alpha = 1.0f - (death_timer - 1.0f) / 0.5f;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
    }

    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // tint sprite based on ai state and hit flash
    if (state == EnemyState::dead) {
        glColor4f(0.8f, 0.3f, 0.3f, alpha);
    } else if (state == EnemyState::attack) {
        glColor4f(1.0f, 0.3f + hit_flash_timer * 0.4f, 0.3f, 1.0f);
    } else if (state == EnemyState::chase) {
        glColor4f(1.0f, 0.6f + hit_flash_timer * 0.3f, 0.3f, 1.0f);
    } else {
        glColor4f(1.0f, 1.0f - hit_flash_timer * 0.4f, 1.0f - hit_flash_timer * 0.4f, 1.0f);
    }

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture_id);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(left_x, bottom_y, left_z);
    glTexCoord2f(1.0f, 0.0f);
    glVertex3f(right_corner_x, bottom_y, right_corner_z);
    glTexCoord2f(1.0f, 1.0f);
    glVertex3f(right_corner_x, top_y, right_corner_z);
    glTexCoord2f(0.0f, 1.0f);
    glVertex3f(left_x, top_y, left_z);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    // draw floating health bar above living enemies
    if (state != EnemyState::dead) {
        float bar_y = top_y + 0.18f;
        float bar_half_width = half_width * 0.9f;
        float health_ratio = static_cast<float>(health_points) / static_cast<float>(enemy_max_health);

        // dark background bar
        glColor4f(0.4f, 0.05f, 0.05f, 0.85f);
        glBegin(GL_QUADS);
        glVertex3f(position_x - right_x * bar_half_width, bar_y, position_z - right_z * bar_half_width);
        glVertex3f(position_x + right_x * bar_half_width, bar_y, position_z + right_z * bar_half_width);
        glVertex3f(position_x + right_x * bar_half_width, bar_y + 0.09f, position_z + right_z * bar_half_width);
        glVertex3f(position_x - right_x * bar_half_width, bar_y + 0.09f, position_z - right_z * bar_half_width);
        glEnd();

        // filled health portion
        float filled_offset = bar_half_width * 2.0f * health_ratio - bar_half_width;
        glColor4f(1.0f - health_ratio, health_ratio, 0.0f, 0.9f);
        glBegin(GL_QUADS);
        glVertex3f(position_x - right_x * bar_half_width, bar_y, position_z - right_z * bar_half_width);
        glVertex3f(position_x + right_x * filled_offset, bar_y, position_z + right_z * filled_offset);
        glVertex3f(position_x + right_x * filled_offset, bar_y + 0.09f, position_z + right_z * filled_offset);
        glVertex3f(position_x - right_x * bar_half_width, bar_y + 0.09f, position_z - right_z * bar_half_width);
        glEnd();
    }

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}
