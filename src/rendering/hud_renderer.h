#pragma once

#include "core/game_config.h"
#include "entities/enemy_manager.h"
#include "entities/player.h"
#include "entities/weapon.h"
#include "world/game_map.h"

// renders the 2d hud overlay, crosshair, status messages, and toggleable minimap
class HudRenderer {
private:
    // controls whether the corner minimap is drawn
    bool show_minimap;

    // private helpers
    void drawMinimap(int viewport_width, int viewport_height, float ui_scale, const GameMap &game_map, const Player &player, const EnemyManager &enemy_manager) const;

public:
    // constructor
    HudRenderer();

    // state and rendering methods
    void toggleMinimap();
    bool isMinimapVisible() const;
    void draw(
        int viewport_width,
        int viewport_height,
        float ui_scale,
        const GameMap &game_map,
        const Player &player,
        const Weapon &weapon,
        const EnemyManager &enemy_manager,
        bool is_lantern_on,
        float hit_marker_timer,
        float display_fps,
        bool is_victory
    ) const;
};
