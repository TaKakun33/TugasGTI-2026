#pragma once

#include "core/game_config.h"
#include "core/input_state.h"
#include "world/game_map.h"

// stores player position, camera angles, health, and damage flash state
class Player {
private:
    // world-space position of the camera eye
    float position_x;
    float position_y;
    float position_z;
    // horizontal and vertical facing angles in degrees
    float yaw_angle;
    float pitch_angle;

    // health counters
    int health_points;
    int max_health_points;
    // red screen flash intensity from 0 to 1 after taking damage
    float damage_flash;
    // advancing phase and intensity for smooth walk head-bob and viewmodel sway
    float walk_bob_phase;
    float walk_bob_amount;

public:
    // constructor
    Player();

    // state update methods
    void reset();
    void setYawAngle(float new_yaw);
    void rotateLook(float delta_yaw, float delta_pitch);
    void update(const InputState &input_state, const GameMap &game_map, float delta_time);
    void updateDamageFlash(float delta_time);
    void takeDamage(int amount);

    // getters
    bool isDead() const;
    float getX() const;
    float getY() const;
    float getZ() const;
    float getYawAngle() const;
    float getPitchAngle() const;
    int getHealth() const;
    int getMaxHealth() const;
    float getDamageFlash() const;
    float getWalkBobPhase() const;
    float getWalkBobAmount() const;
};
