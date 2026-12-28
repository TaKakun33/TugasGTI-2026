#include "rendering/hud_renderer.h"

#include "rendering/bitmap_font.h"

// constructor

// HudRenderer::HudRenderer()
// └── starts with the minimap hidden until toggled with M
HudRenderer::HudRenderer() : show_minimap(false) {
}

// state and rendering methods

// void HudRenderer::toggleMinimap()
// └── shows or hides the top-right corner minimap
void HudRenderer::toggleMinimap() {
    show_minimap = !show_minimap;
}

// bool HudRenderer::isMinimapVisible() const
// └── returns true if the minimap is currently enabled
bool HudRenderer::isMinimapVisible() const {
    return show_minimap;
}

// void HudRenderer::draw(...) const
// └── draws damage flash, hp bar, enemy counter, controls, crosshair, minimap, and end screens
void HudRenderer::draw(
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
) const {
    float scale = ui_scale > 0.5f ? ui_scale : 1.0f;

    // set up 2d orthographic screen coordinates
    glViewport(0, 0, viewport_width, viewport_height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(viewport_width), 0.0, static_cast<double>(viewport_height), -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // full-screen red flash when the player takes damage
    float damage_flash = player.getDamageFlash();
    if (damage_flash > 0.0f) {
        glColor4f(0.9f, 0.05f, 0.05f, damage_flash * 0.45f);
        glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(static_cast<float>(viewport_width), 0.0f);
        glVertex2f(static_cast<float>(viewport_width), static_cast<float>(viewport_height));
        glVertex2f(0.0f, static_cast<float>(viewport_height));
        glEnd();
    }

    // player health label and bar scaled for retina displays
    float health_ratio = static_cast<float>(player.getHealth()) / static_cast<float>(player.getMaxHealth());
    float bar_x = 54.0f * scale;
    float bar_y = 36.0f * scale;
    float bar_width = 180.0f * scale;
    float bar_height = 20.0f * scale;

    glColor4f(0.95f, 0.85f, 0.7f, 1.0f);
    BitmapFont::drawText(12.0f * scale, 40.0f * scale, 2.0f * scale, "HP:");

    glColor4f(0.25f, 0.06f, 0.06f, 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(bar_x, bar_y);
    glVertex2f(bar_x + bar_width, bar_y);
    glVertex2f(bar_x + bar_width, bar_y + bar_height);
    glVertex2f(bar_x, bar_y + bar_height);
    glEnd();

    glColor4f(1.0f - health_ratio, health_ratio, 0.05f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(bar_x, bar_y);
    glVertex2f(bar_x + bar_width * health_ratio, bar_y);
    glVertex2f(bar_x + bar_width * health_ratio, bar_y + bar_height);
    glVertex2f(bar_x, bar_y + bar_height);
    glEnd();

    glColor4f(0.7f, 0.7f, 0.6f, 1.0f);
    glLineWidth(1.5f * scale);
    glBegin(GL_LINE_LOOP);
    glVertex2f(bar_x, bar_y);
    glVertex2f(bar_x + bar_width, bar_y);
    glVertex2f(bar_x + bar_width, bar_y + bar_height);
    glVertex2f(bar_x, bar_y + bar_height);
    glEnd();

    // alive enemy counter text
    int alive_count = enemy_manager.countAlive();
    int total_count = enemy_manager.countTotal();
    char counter_text[64];
    std::snprintf(counter_text, sizeof(counter_text), "Musuh: %d/%d", alive_count, total_count);
    glColor4f(1.0f, 0.7f, 0.3f, 1.0f);
    BitmapFont::drawText(12.0f * scale, 66.0f * scale, 2.0f * scale, counter_text);

    // top-left live fps readout and lantern state indicator
    char status_text[64];
    std::snprintf(status_text, sizeof(status_text), "FPS: %.0f  Lentera: %s", display_fps, is_lantern_on ? "ON" : "OFF");
    glColor4f(is_lantern_on ? 1.0f : 0.6f, is_lantern_on ? 0.9f : 0.65f, 0.55f, 0.9f);
    BitmapFont::drawText(12.0f * scale, static_cast<float>(viewport_height) - 24.0f * scale, 1.6f * scale, status_text);

    // control hint along the bottom edge
    glColor4f(0.9f, 0.9f, 0.7f, 1.0f);
    const char *control_hint = "[WASD] Gerak [Mouse] Bidik [LMB/SPACE] Tembak [F] Lentera [M] Peta [TAB] Kursor [R] Restart [ESC] Keluar";
    BitmapFont::drawText(12.0f * scale, 10.0f * scale, 1.35f * scale, control_hint);

    // center crosshair that flashes orange during muzzle flash
    float center_x = static_cast<float>(viewport_width) * 0.5f;
    float center_y = static_cast<float>(viewport_height) * 0.5f;
    float arm = 9.0f * scale;
    bool flash_crosshair = weapon.isMuzzleFlashActive();
    glColor3f(1.0f, flash_crosshair ? 0.3f : 1.0f, flash_crosshair ? 0.1f : 0.6f);
    glLineWidth(2.0f * scale);
    glBegin(GL_LINES);
    glVertex2f(center_x - arm, center_y);
    glVertex2f(center_x + arm, center_y);
    glVertex2f(center_x, center_y - arm);
    glVertex2f(center_x, center_y + arm);
    glEnd();

    // diagonal red hit-marker X when a shot damages an enemy
    if (hit_marker_timer > 0.0f) {
        float inner = 5.0f * scale;
        float outer = 14.0f * scale;
        float alpha = std::min(1.0f, hit_marker_timer * 5.0f);
        glColor4f(1.0f, 0.25f, 0.15f, alpha);
        glLineWidth(2.5f * scale);
        glBegin(GL_LINES);
        glVertex2f(center_x - outer, center_y - outer);
        glVertex2f(center_x - inner, center_y - inner);
        glVertex2f(center_x + outer, center_y - outer);
        glVertex2f(center_x + inner, center_y - inner);
        glVertex2f(center_x - outer, center_y + outer);
        glVertex2f(center_x - inner, center_y + inner);
        glVertex2f(center_x + outer, center_y + outer);
        glVertex2f(center_x + inner, center_y + inner);
        glEnd();
    }

    // draw optional corner minimap before end overlays so they cover it cleanly
    if (show_minimap) {
        drawMinimap(viewport_width, viewport_height, scale, game_map, player, enemy_manager);
        // restore full-window viewport and orthographic projection after minimap
        glViewport(0, 0, viewport_width, viewport_height);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0.0, static_cast<double>(viewport_width), 0.0, static_cast<double>(viewport_height), -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    // game over overlay
    if (player.isDead()) {
        glColor4f(0.0f, 0.0f, 0.0f, 0.72f);
        glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(static_cast<float>(viewport_width), 0.0f);
        glVertex2f(static_cast<float>(viewport_width), static_cast<float>(viewport_height));
        glVertex2f(0.0f, static_cast<float>(viewport_height));
        glEnd();

        glColor4f(1.0f, 0.15f, 0.15f, 1.0f);
        const char *game_over_text = "== KAMU MATI ==  Tekan R untuk restart";
        float text_width = BitmapFont::measureWidth(2.5f * scale, game_over_text);
        BitmapFont::drawText(center_x - text_width * 0.5f, center_y, 2.5f * scale, game_over_text);
    } else if (is_victory) {
        // victory overlay when all enemies are defeated
        glColor4f(0.0f, 0.0f, 0.0f, 0.62f);
        glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(static_cast<float>(viewport_width), 0.0f);
        glVertex2f(static_cast<float>(viewport_width), static_cast<float>(viewport_height));
        glVertex2f(0.0f, static_cast<float>(viewport_height));
        glEnd();

        glColor4f(0.3f, 1.0f, 0.4f, 1.0f);
        const char *victory_text = "== SEMUA MUSUH DIKALAHKAN! ==  Tekan R untuk main lagi";
        float text_width = BitmapFont::measureWidth(2.5f * scale, victory_text);
        BitmapFont::drawText(center_x - text_width * 0.5f, center_y, 2.5f * scale, victory_text);
    }

    // restore default opengl state after hud drawing
    glDisable(GL_BLEND);
    glLineWidth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

// private helpers

// void HudRenderer::drawMinimap(...) const
// └── draws a compact top-down map with walls, living enemies, and player arrow
void HudRenderer::drawMinimap(int viewport_width, int viewport_height, float ui_scale, const GameMap &game_map, const Player &player, const EnemyManager &enemy_manager) const {
    int minimap_size = static_cast<int>(160.0f * ui_scale);
    int margin = static_cast<int>(10.0f * ui_scale);
    int origin_x = viewport_width - minimap_size - margin;
    int origin_y = viewport_height - minimap_size - margin;

    glViewport(origin_x, origin_y, minimap_size, minimap_size);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(map_width) * cell_size, static_cast<double>(map_height) * cell_size, 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // semi-transparent dark backdrop
    glColor4f(0.1f, 0.1f, 0.08f, 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(static_cast<float>(map_width) * cell_size, 0.0f);
    glVertex2f(static_cast<float>(map_width) * cell_size, static_cast<float>(map_height) * cell_size);
    glVertex2f(0.0f, static_cast<float>(map_height) * cell_size);
    glEnd();

    // draw walls and floor cells
    glBegin(GL_QUADS);
    for (int cell_z = 0; cell_z < map_height; cell_z++) {
        for (int cell_x = 0; cell_x < map_width; cell_x++) {
            float pos_x = static_cast<float>(cell_x) * cell_size;
            float pos_z = static_cast<float>(cell_z) * cell_size;
            if (game_map.isWall(cell_x, cell_z)) {
                glColor3f(0.55f, 0.55f, 0.42f);
            } else {
                glColor3f(0.22f, 0.22f, 0.18f);
            }
            glVertex2f(pos_x, pos_z);
            glVertex2f(pos_x + cell_size, pos_z);
            glVertex2f(pos_x + cell_size, pos_z + cell_size);
            glVertex2f(pos_x, pos_z + cell_size);
        }
    }
    glEnd();

    // draw living enemies as colored dots
    float marker_size = 0.85f;
    for (const Enemy &enemy : enemy_manager.getEnemies()) {
        if (!enemy.isAlive()) {
            continue;
        }
        bool is_alert = enemy.getState() == EnemyState::chase || enemy.getState() == EnemyState::attack;
        glColor3f(is_alert ? 1.0f : 0.3f, is_alert ? 0.2f : 0.9f, 0.2f);
        glBegin(GL_QUADS);
        glVertex2f(enemy.getX() - marker_size, enemy.getZ() - marker_size);
        glVertex2f(enemy.getX() + marker_size, enemy.getZ() - marker_size);
        glVertex2f(enemy.getX() + marker_size, enemy.getZ() + marker_size);
        glVertex2f(enemy.getX() - marker_size, enemy.getZ() + marker_size);
        glEnd();
    }

    // draw directional yellow arrow for the player
    float angle_radians = degreesToRadians(player.getYawAngle());
    float tip_x = player.getX() + std::cos(angle_radians) * 2.4f;
    float tip_z = player.getZ() + std::sin(angle_radians) * 2.4f;
    float left_x = player.getX() + std::cos(angle_radians + 2.4f) * 1.5f;
    float left_z = player.getZ() + std::sin(angle_radians + 2.4f) * 1.5f;
    float right_x = player.getX() + std::cos(angle_radians - 2.4f) * 1.5f;
    float right_z = player.getZ() + std::sin(angle_radians - 2.4f) * 1.5f;

    glColor3f(1.0f, 0.85f, 0.1f);
    glBegin(GL_TRIANGLES);
    glVertex2f(tip_x, tip_z);
    glVertex2f(left_x, left_z);
    glVertex2f(right_x, right_z);
    glEnd();
}
