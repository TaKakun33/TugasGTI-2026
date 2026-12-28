#include "rendering/primitive_mesh.h"

// geometry drawing methods

// void PrimitiveMesh::drawCube(float size)
// └── draws a unit-centered solid cube scaled to the requested side length
void PrimitiveMesh::drawCube(float size) {
    float half = size * 0.5f;

    glBegin(GL_QUADS);
    // front face
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-half, -half, half);
    glVertex3f(half, -half, half);
    glVertex3f(half, half, half);
    glVertex3f(-half, half, half);

    // back face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(half, -half, -half);
    glVertex3f(-half, -half, -half);
    glVertex3f(-half, half, -half);
    glVertex3f(half, half, -half);

    // left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-half, -half, -half);
    glVertex3f(-half, -half, half);
    glVertex3f(-half, half, half);
    glVertex3f(-half, half, -half);

    // right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(half, -half, half);
    glVertex3f(half, -half, -half);
    glVertex3f(half, half, -half);
    glVertex3f(half, half, half);

    // top face
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-half, half, half);
    glVertex3f(half, half, half);
    glVertex3f(half, half, -half);
    glVertex3f(-half, half, -half);

    // bottom face
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-half, -half, -half);
    glVertex3f(half, -half, -half);
    glVertex3f(half, -half, half);
    glVertex3f(-half, -half, half);
    glEnd();
}

// void PrimitiveMesh::drawSphere(float radius, int slices, int stacks)
// └── draws a uv sphere centered at the origin using triangle strips
void PrimitiveMesh::drawSphere(float radius, int slices, int stacks) {
    for (int stack = 0; stack < stacks; stack++) {
        float lat_low = pi_value * (-0.5f + static_cast<float>(stack) / static_cast<float>(stacks));
        float lat_high = pi_value * (-0.5f + static_cast<float>(stack + 1) / static_cast<float>(stacks));
        float sin_low = std::sin(lat_low);
        float cos_low = std::cos(lat_low);
        float sin_high = std::sin(lat_high);
        float cos_high = std::cos(lat_high);

        glBegin(GL_TRIANGLE_STRIP);
        for (int slice = 0; slice <= slices; slice++) {
            float longitude = 2.0f * pi_value * static_cast<float>(slice) / static_cast<float>(slices);
            float cos_lon = std::cos(longitude);
            float sin_lon = std::sin(longitude);

            // lower ring vertex
            glNormal3f(cos_lon * cos_low, sin_low, sin_lon * cos_low);
            glVertex3f(radius * cos_lon * cos_low, radius * sin_low, radius * sin_lon * cos_low);

            // upper ring vertex
            glNormal3f(cos_lon * cos_high, sin_high, sin_lon * cos_high);
            glVertex3f(radius * cos_lon * cos_high, radius * sin_high, radius * sin_lon * cos_high);
        }
        glEnd();
    }
}
