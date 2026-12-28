#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "rendering/texture_manager.h"

// constructor

// TextureManager::TextureManager()
// └── zeroes all texture handles until loadAll is called
TextureManager::TextureManager() : texture_ids{} {
}

// loading and lookup methods

// void TextureManager::loadAll()
// └── loads the wall, floor, ceiling, and enemy sprite textures from disk
void TextureManager::loadAll() {
    loadTexture(TextureId::wall, "Wall_sprite.png");
    loadTexture(TextureId::floor, "Floor_sprite.png");
    loadTexture(TextureId::ceiling, "Ceiling_sprite.png");
    loadTexture(TextureId::enemy, "Enemy_sprite.jpeg");
}

// GLuint TextureManager::getTexture(TextureId texture_id) const
// └── returns the opengl texture handle for the requested texture slot
GLuint TextureManager::getTexture(TextureId texture_id) const {
    int index = static_cast<int>(texture_id);
    if (index < 0 || index >= static_cast<int>(TextureId::count)) {
        return 0;
    }
    return texture_ids[index];
}

// private helper

// bool TextureManager::loadTexture(TextureId texture_id, const char *file_path)
// └── loads an image via stb_image and uploads mipmapped rgba texture data
bool TextureManager::loadTexture(TextureId texture_id, const char *file_path) {
    int image_width = 0;
    int image_height = 0;
    int channel_count = 0;

    // flip vertically so opengl uv origin matches image bottom-left
    stbi_set_flip_vertically_on_load(1);
    unsigned char *pixel_data = stbi_load(file_path, &image_width, &image_height, &channel_count, 4);
    if (!pixel_data) {
        std::fprintf(stderr, "failed to load texture: %s\n", file_path);
        return false;
    }

    int slot_index = static_cast<int>(texture_id);
    glGenTextures(1, &texture_ids[slot_index]);
    glBindTexture(GL_TEXTURE_2D, texture_ids[slot_index]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    gluBuild2DMipmaps(GL_TEXTURE_2D, 4, image_width, image_height, GL_RGBA, GL_UNSIGNED_BYTE, pixel_data);
    stbi_image_free(pixel_data);
    return true;
}
