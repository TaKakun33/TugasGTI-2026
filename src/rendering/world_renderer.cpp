#include "rendering/world_renderer.h"

// camera and world rendering methods

// void WorldRenderer::applyCamera(const Player &player, int window_width, int window_height) const
// └── sets up perspective projection and positions the camera using yaw and pitch angles
void WorldRenderer::applyCamera(const Player &player, int window_width, int window_height) const {
    float yaw_radians = degreesToRadians(player.getYawAngle());
    float pitch_radians = degreesToRadians(player.getPitchAngle());
    float cos_pitch = std::cos(pitch_radians);

    // subtle vertical head-bob while walking
    float eye_y = player.getY() + std::sin(player.getWalkBobPhase() * 2.0f) * 0.035f * player.getWalkBobAmount();

    // build the 3d look-at target one unit ahead along the view vector
    float look_x = player.getX() + std::cos(yaw_radians) * cos_pitch;
    float look_y = eye_y + std::sin(pitch_radians);
    float look_z = player.getZ() + std::sin(yaw_radians) * cos_pitch;

    glViewport(0, 0, window_width, window_height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(70.0, static_cast<double>(window_width) / static_cast<double>(window_height), 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(player.getX(), eye_y, player.getZ(), look_x, look_y, look_z, 0.0, 1.0, 0.0);
}

// void WorldRenderer::drawFloorAndCeiling(const GameMap &game_map, const TextureManager &texture_manager) const
// └── draws per-cell floor and ceiling quads so fixed-function point lighting illuminates them
void WorldRenderer::drawFloorAndCeiling(const GameMap &game_map, const TextureManager &texture_manager) const {
    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    // draw floor tiles only on open cells
    glBindTexture(GL_TEXTURE_2D, texture_manager.getTexture(TextureId::floor));
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int cell_z = 0; cell_z < map_height; cell_z++) {
        for (int cell_x = 0; cell_x < map_width; cell_x++) {
            if (game_map.isWall(cell_x, cell_z)) {
                continue;
            }
            float min_x = static_cast<float>(cell_x) * cell_size;
            float max_x = min_x + cell_size;
            float min_z = static_cast<float>(cell_z) * cell_size;
            float max_z = min_z + cell_size;

            glTexCoord2f(0.0f, 0.0f);
            glVertex3f(min_x, 0.0f, min_z);
            glTexCoord2f(1.0f, 0.0f);
            glVertex3f(max_x, 0.0f, min_z);
            glTexCoord2f(1.0f, 1.0f);
            glVertex3f(max_x, 0.0f, max_z);
            glTexCoord2f(0.0f, 1.0f);
            glVertex3f(min_x, 0.0f, max_z);
        }
    }
    glEnd();

    // draw ceiling tiles only on open cells
    glBindTexture(GL_TEXTURE_2D, texture_manager.getTexture(TextureId::ceiling));
    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int cell_z = 0; cell_z < map_height; cell_z++) {
        for (int cell_x = 0; cell_x < map_width; cell_x++) {
            if (game_map.isWall(cell_x, cell_z)) {
                continue;
            }
            float min_x = static_cast<float>(cell_x) * cell_size;
            float max_x = min_x + cell_size;
            float min_z = static_cast<float>(cell_z) * cell_size;
            float max_z = min_z + cell_size;

            glTexCoord2f(0.0f, 0.0f);
            glVertex3f(min_x, wall_height, min_z);
            glTexCoord2f(1.0f, 0.0f);
            glVertex3f(max_x, wall_height, min_z);
            glTexCoord2f(1.0f, 1.0f);
            glVertex3f(max_x, wall_height, max_z);
            glTexCoord2f(0.0f, 1.0f);
            glVertex3f(min_x, wall_height, max_z);
        }
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

// void WorldRenderer::drawMaze(const GameMap &game_map, const TextureManager &texture_manager) const
// └── iterates the grid and draws exposed vertical faces for every solid wall cell
void WorldRenderer::drawMaze(const GameMap &game_map, const TextureManager &texture_manager) const {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture_manager.getTexture(TextureId::wall));
    glColor3f(1.0f, 1.0f, 1.0f);

    for (int cell_z = 0; cell_z < map_height; cell_z++) {
        for (int cell_x = 0; cell_x < map_width; cell_x++) {
            if (game_map.isWall(cell_x, cell_z)) {
                drawWallCube(game_map, cell_x, cell_z);
            }
        }
    }

    glDisable(GL_TEXTURE_2D);
}

// private helper

// void WorldRenderer::drawWallCube(const GameMap &game_map, int cell_x, int cell_z) const
// └── draws only the exposed side faces of a wall cell and skips the top to avoid z-fighting
void WorldRenderer::drawWallCube(const GameMap &game_map, int cell_x, int cell_z) const {
    float min_x = static_cast<float>(cell_x) * cell_size;
    float max_x = min_x + cell_size;
    float min_z = static_cast<float>(cell_z) * cell_size;
    float max_z = min_z + cell_size;
    float bottom_y = 0.0f;
    float top_y = wall_height;

    // north face (facing negative z)
    if (!game_map.isWall(cell_x, cell_z - 1)) {
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(min_x, bottom_y, min_z);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(max_x, bottom_y, min_z);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(max_x, top_y, min_z);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(min_x, top_y, min_z);
        glEnd();
    }

    // south face (facing positive z)
    if (!game_map.isWall(cell_x, cell_z + 1)) {
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(max_x, bottom_y, max_z);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(min_x, bottom_y, max_z);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(min_x, top_y, max_z);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(max_x, top_y, max_z);
        glEnd();
    }

    // west face (facing negative x)
    if (!game_map.isWall(cell_x - 1, cell_z)) {
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(min_x, bottom_y, max_z);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(min_x, bottom_y, min_z);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(min_x, top_y, min_z);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(min_x, top_y, max_z);
        glEnd();
    }

    // east face (facing positive x)
    if (!game_map.isWall(cell_x + 1, cell_z)) {
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(max_x, bottom_y, min_z);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(max_x, bottom_y, max_z);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(max_x, top_y, max_z);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(max_x, top_y, min_z);
        glEnd();
    }
}
