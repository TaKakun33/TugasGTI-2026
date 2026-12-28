#pragma once

#include "core/game_config.h"

// draws crisp 5x7 bitmap text quads for hud overlays without glut
class BitmapFont {
private:
    // private glyph helper
    static const unsigned char *getGlyphRows(char character);

public:
    // text rendering and measurement methods
    static void drawText(float pos_x, float pos_y, float scale, const char *text);
    static float measureWidth(float scale, const char *text);
};
