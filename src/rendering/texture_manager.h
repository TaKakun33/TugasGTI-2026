#pragma once

#include "core/game_config.h"

// loads and owns all opengl textures used by the game
class TextureManager {
private:
    // opengl texture handles indexed by TextureId
    GLuint texture_ids[static_cast<int>(TextureId::count)];

    // private helper
    bool loadTexture(TextureId texture_id, const char *file_path);

public:
    // constructor
    TextureManager();

    // loading and lookup methods
    void loadAll();
    GLuint getTexture(TextureId texture_id) const;
};
