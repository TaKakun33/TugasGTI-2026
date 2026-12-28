#include "entities/player.h"

// constructor

// Player::Player()
// └── initializes the player at the default spawn point and full health
Player::Player()
    : position_x(0.0f),
      position_y(0.0f),
      position_z(0.0f),
      yaw_angle(90.0f),
      pitch_angle(0.0f),
      health_points(player_max_health),
      max_health_points(player_max_health),
      damage_flash(0.0f),
      walk_bob_phase(0.0f),
      walk_bob_amount(0.0f) {
    reset();
}

// state update methods

// void Player::reset()
// └── resets spawn position, angles, health, flash, and bob for a new match
void Player::reset() {
    // spawn inside the guaranteed open corner room
    position_x = 1.5f * cell_size;
    position_y = wall_height * 0.45f;
    position_z = 1.5f * cell_size;
    // face into the maze along positive z with level gaze
    yaw_angle = 90.0f;
    pitch_angle = 0.0f;

    // restore full health and clear hit flash and walk bob
    health_points = max_health_points;
    damage_flash = 0.0f;
    walk_bob_phase = 0.0f;
    walk_bob_amount = 0.0f;
}

// void Player::setYawAngle(float new_yaw)
// └── sets the horizontal facing angle wrapped into [0, 360)
void Player::setYawAngle(float new_yaw) {
    yaw_angle = new_yaw;
    while (yaw_angle >= 360.0f) {
        yaw_angle -= 360.0f;
    }
    while (yaw_angle < 0.0f) {
        yaw_angle += 360.0f;
    }
}

// void Player::rotateLook(float delta_yaw, float delta_pitch)
// └── applies mouse look deltas, wraps yaw into [0, 360), and clamps pitch
void Player::rotateLook(float delta_yaw, float delta_pitch) {
    // update horizontal facing and wrap smoothly around 360 degrees
    yaw_angle += delta_yaw;
    while (yaw_angle >= 360.0f) {
        yaw_angle -= 360.0f;
    }
    while (yaw_angle < 0.0f) {
        yaw_angle += 360.0f;
    }

    // update vertical look angle and clamp to avoid flipping upside down
    pitch_angle += delta_pitch;
    if (pitch_angle > max_pitch_angle) {
        pitch_angle = max_pitch_angle;
    } else if (pitch_angle < -max_pitch_angle) {
        pitch_angle = -max_pitch_angle;
    }
}

// void Player::update(const InputState &input_state, const GameMap &game_map, float delta_time)
// └── moves smoothly along forward/strafe directions using delta_time and wall sliding
void Player::update(const InputState &input_state, const GameMap &game_map, float delta_time) {
    // compute forward unit vector on the horizontal plane
    float angle_radians = degreesToRadians(yaw_angle);
    float forward_x = std::cos(angle_radians);
    float forward_z = std::sin(angle_radians);

    // perpendicular right-hand strafe vector for openGL y-up coordinates
    float right_x = -forward_z;
    float right_z = forward_x;

    // accumulate movement direction from live polled wasd state
    float move_x = 0.0f;
    float move_z = 0.0f;
    if (input_state.isMovingForward()) {
        move_x += forward_x;
        move_z += forward_z;
    }
    if (input_state.isMovingBackward()) {
        move_x -= forward_x;
        move_z -= forward_z;
    }
    if (input_state.isMovingRight()) {
        move_x += right_x;
        move_z += right_z;
    }
    if (input_state.isMovingLeft()) {
        move_x -= right_x;
        move_z -= right_z;
    }

    // normalize so diagonal movement moves at the exact same speed as straight movement
    float move_length = std::sqrt(move_x * move_x + move_z * move_z);
    bool is_moving = move_length > 0.001f;
    if (is_moving) {
        float step_distance = player_move_speed * delta_time;
        move_x = (move_x / move_length) * step_distance;
        move_z = (move_z / move_length) * step_distance;
    }

    // slide along x axis independently if z is blocked
    float candidate_x = position_x + move_x;
    if (game_map.canStandAt(candidate_x, position_z, player_collision_radius)) {
        position_x = candidate_x;
    }

    // slide along z axis independently if x is blocked
    float candidate_z = position_z + move_z;
    if (game_map.canStandAt(position_x, candidate_z, player_collision_radius)) {
        position_z = candidate_z;
    }

    // smoothly blend walk bob phase and amplitude
    if (is_moving) {
        walk_bob_phase += delta_time * 9.5f;
        walk_bob_amount += (1.0f - walk_bob_amount) * std::min(1.0f, delta_time * 10.0f);
    } else {
        walk_bob_amount += (0.0f - walk_bob_amount) * std::min(1.0f, delta_time * 10.0f);
    }
}

// void Player::updateDamageFlash(float delta_time)
// └── fades out the red damage overlay over time
void Player::updateDamageFlash(float delta_time) {
    if (damage_flash > 0.0f) {
        damage_flash -= damage_flash_decay * delta_time;
        if (damage_flash < 0.0f) {
            damage_flash = 0.0f;
        }
    }
}

// void Player::takeDamage(int amount)
// └── subtracts health, clamps at zero, and triggers the red hit flash
void Player::takeDamage(int amount) {
    // ignore non-positive damage values
    if (amount <= 0) {
        return;
    }

    health_points -= amount;
    if (health_points < 0) {
        health_points = 0;
    }

    // show full flash intensity on impact
    damage_flash = 1.0f;
}

// getters

// bool Player::isDead() const
// └── returns true when player health has dropped to zero
bool Player::isDead() const {
    return health_points <= 0;
}

// float Player::getX() const
// └── returns the player world x coordinate
float Player::getX() const {
    return position_x;
}

// float Player::getY() const
// └── returns the player eye height y coordinate
float Player::getY() const {
    return position_y;
}

// float Player::getZ() const
// └── returns the player world z coordinate
float Player::getZ() const {
    return position_z;
}

// float Player::getYawAngle() const
// └── returns the player horizontal facing angle in degrees
float Player::getYawAngle() const {
    return yaw_angle;
}

// float Player::getPitchAngle() const
// └── returns the player vertical look angle in degrees
float Player::getPitchAngle() const {
    return pitch_angle;
}

// int Player::getHealth() const
// └── returns current player health points
int Player::getHealth() const {
    return health_points;
}

// int Player::getMaxHealth() const
// └── returns maximum player health points
int Player::getMaxHealth() const {
    return max_health_points;
}

// float Player::getDamageFlash() const
// └── returns current red screen flash alpha factor
float Player::getDamageFlash() const {
    return damage_flash;
}

// float Player::getWalkBobPhase() const
// └── returns the continuous oscillation phase used for head-bob and viewmodel sway
float Player::getWalkBobPhase() const {
    return walk_bob_phase;
}

// float Player::getWalkBobAmount() const
// └── returns the smoothed 0-to-1 walk intensity multiplier
float Player::getWalkBobAmount() const {
    return walk_bob_amount;
}
