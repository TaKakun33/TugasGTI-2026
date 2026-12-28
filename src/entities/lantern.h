#pragma once

#include "core/game_config.h"
#include "entities/player.h"

// manages the handheld flickering lantern light, world fog, and overlay model
class Lantern {
private:
    // whether the lantern light is currently turned on
    bool is_enabled;
    // advancing time value used for flicker and pulse waves
    float flicker_time;
    // base intensity multiplier for the warm lantern light
    float base_brightness;
    // effective distance used to compute attenuation
    float light_range;

public:
    // constructor
    Lantern();

    // state methods
    void reset();
    void toggle();
    bool isEnabled() const;
    void update(float delta_time);

    // rendering methods
    void applyLightingAndFog(const Player &player) const;
    void drawOverlay(int viewport_width, int viewport_height, float bob_phase, float bob_amount) const;
};
