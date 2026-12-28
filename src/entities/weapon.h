#pragma once

#include "core/game_config.h"
#include "entities/player.h"

// manages pistol recoil animation, firing cooldown, and viewmodel rendering
class Weapon {
private:
    // true while recoil animation is playing
    bool is_firing;
    // elapsed seconds in the current firing animation
    float fire_timer;
    // remaining seconds before the next shot is allowed
    float cooldown_timer;

    // private rendering helper
    void drawPistolModel(bool show_muzzle_flash) const;

public:
    // constructor
    Weapon();

    // state methods
    void reset();
    bool tryFire();
    void update(float delta_time);

    // getters
    bool isFiring() const;
    bool isMuzzleFlashActive() const;

    // rendering methods
    void applyMuzzleFlashLight(const Player &player) const;
    void drawOverlay(int viewport_width, int viewport_height, float bob_phase, float bob_amount) const;
};
