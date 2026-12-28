#pragma once

#include "core/game_config.h"

// provides simple procedural 3d primitives without relying on glut
class PrimitiveMesh {
public:
    // geometry drawing methods
    static void drawCube(float size);
    static void drawSphere(float radius, int slices, int stacks);
};
