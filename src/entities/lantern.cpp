#include "entities/lantern.h"

// constructor

// Lantern::Lantern()
// └── starts with the lantern turned on and default warm light settings
Lantern::Lantern()
    : is_enabled(true),
      flicker_time(0.0f),
      base_brightness(1.3f),
      light_range(12.0f) {
}

// state methods

// void Lantern::reset()
// └── turns the lantern back on and resets flicker timing on restart
void Lantern::reset() {
    is_enabled = true;
    flicker_time = 0.0f;
}

// void Lantern::toggle()
// └── switches the lantern between on and off
void Lantern::toggle() {
    is_enabled = !is_enabled;
}

// bool Lantern::isEnabled() const
// └── returns true when the lantern is currently shining
bool Lantern::isEnabled() const {
    return is_enabled;
}

// void Lantern::update(float delta_time)
// └── advances the time variable that drives flame flicker and pulsing
void Lantern::update(float delta_time) {
    flicker_time += delta_time * 2.5f;
}

// rendering methods

// void Lantern::applyLightingAndFog(const Player &player) const
// └── configures world light0, color material, and linear fog before drawing geometry
void Lantern::applyLightingAndFog(const Player &player) const {
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // subtle default material sheen
    GLfloat material_specular[4] = {0.1f, 0.1f, 0.1f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, material_specular);
    glMateriali(GL_FRONT, GL_SHININESS, 4);

    // keep global ambient very dark for backrooms atmosphere
    GLfloat global_ambient[4] = {
        is_enabled ? 0.06f : 0.01f,
        is_enabled ? 0.05f : 0.01f,
        is_enabled ? 0.04f : 0.015f,
        1.0f
    };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);

    // keep the point light directly at the player so it never clips inside walls
    GLfloat light_position[4] = {
        player.getX(),
        player.getY() + 0.25f,
        player.getZ(),
        1.0f
    };

    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    if (is_enabled) {
        // gentle layered sine waves simulate a real flickering flame
        float flicker = 0.85f + 0.15f * std::sin(flicker_time * 3.5f) * std::cos(flicker_time * 7.3f);
        GLfloat diffuse_on[4] = {
            1.0f * flicker * base_brightness,
            0.88f * flicker * base_brightness,
            0.55f * flicker * base_brightness,
            1.0f
        };
        GLfloat specular_on[4] = {
            0.4f * flicker,
            0.3f * flicker,
            0.15f * flicker,
            1.0f
        };
        GLfloat ambient_on[4] = {0.06f, 0.05f, 0.03f, 1.0f};

        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse_on);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular_on);
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient_on);

        glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.55f);
        glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 1.1f / light_range);
        glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.9f / (light_range * light_range));
    } else {
        // faint cool glow when the lantern is toggled off
        GLfloat diffuse_off[4] = {0.06f, 0.07f, 0.11f, 1.0f};
        GLfloat specular_off[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        GLfloat ambient_off[4] = {0.01f, 0.01f, 0.02f, 1.0f};

        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse_off);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular_off);
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient_off);

        glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.35f);
        glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.15f);
    }

    glDisable(GL_LIGHT1);

    // configure distance fog matching the lantern radius
    glEnable(GL_FOG);
    GLfloat fog_color[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    glFogfv(GL_FOG_COLOR, fog_color);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    if (is_enabled) {
        glFogf(GL_FOG_START, 3.0f);
        glFogf(GL_FOG_END, 15.0f);
    } else {
        glFogf(GL_FOG_START, 0.5f);
        glFogf(GL_FOG_END, 3.0f);
    }
}

// void Lantern::drawOverlay(int viewport_width, int viewport_height, float bob_phase, float bob_amount) const
// └── draws a compact handheld lantern on the bottom-left with walk sway
void Lantern::drawOverlay(int viewport_width, int viewport_height, float bob_phase, float bob_amount) const {
    if (!is_enabled) {
        return;
    }

    float pulse = 1.0f + 0.18f * std::sin(flicker_time * 4.0f);
    float flicker = 0.8f + 0.2f * std::sin(flicker_time * 2.0f);
    float sway_x = std::cos(bob_phase) * 0.008f * bob_amount;
    float sway_y = std::sin(bob_phase * 2.0f) * 0.006f * bob_amount;

    // use a clean near-plane perspective for the handheld lantern
    glViewport(0, 0, viewport_width, viewport_height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(70.0, static_cast<double>(viewport_width) / static_cast<double>(viewport_height), 0.01, 10.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    // tucked compactly into the lower-left corner above the hp bar
    glTranslatef(-0.28f + sway_x, -0.19f + sway_y, -0.44f);
    glRotatef(-8.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(10.0f, 0.0f, 0.0f, 1.0f);

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // lantern dimensions
    float lantern_height = 0.19f;
    float lantern_radius = 0.048f;

    // bottom metal rim
    glColor3f(0.10f, 0.10f, 0.10f);
    glBegin(GL_TRIANGLE_STRIP);
    for (int step = 0; step <= 24; step++) {
        float angle = static_cast<float>(step) * (2.0f * pi_value / 24.0f);
        float circle_x = std::cos(angle) * lantern_radius;
        float circle_z = std::sin(angle) * lantern_radius;
        glVertex3f(circle_x * 0.95f, 0.0f, circle_z * 0.95f);
        glVertex3f(circle_x, 0.015f, circle_z);
    }
    glEnd();

    // top metal rim
    glBegin(GL_TRIANGLE_STRIP);
    for (int step = 0; step <= 24; step++) {
        float angle = static_cast<float>(step) * (2.0f * pi_value / 24.0f);
        float circle_x = std::cos(angle) * lantern_radius;
        float circle_z = std::sin(angle) * lantern_radius;
        glVertex3f(circle_x, lantern_height - 0.015f, circle_z);
        glVertex3f(circle_x * 0.95f, lantern_height, circle_z * 0.95f);
    }
    glEnd();

    // curved handle arch
    glBegin(GL_LINE_STRIP);
    for (int step = 0; step <= 12; step++) {
        float angle = pi_value * static_cast<float>(step) / 12.0f;
        glVertex3f(std::cos(angle) * lantern_radius * 0.7f, lantern_height + std::sin(angle) * lantern_radius * 0.7f, 0.0f);
    }
    glEnd();

    // glowing diamond flame inside the glass
    glPushMatrix();
    glTranslatef(0.0f, lantern_height * 0.5f, 0.0f);
    float flame_size = 0.032f * pulse;
    glColor3f(1.0f, 0.92f, 0.50f);
    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, flame_size, 0.0f);
    glVertex3f(-flame_size * 0.7f, 0.0f, 0.0f);
    glVertex3f(0.0f, -flame_size, 0.0f);
    glVertex3f(0.0f, flame_size, 0.0f);
    glVertex3f(0.0f, -flame_size, 0.0f);
    glVertex3f(flame_size * 0.7f, 0.0f, 0.0f);
    glEnd();
    glPopMatrix();

    // subtle warm translucent glass cylinder around the flame
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    float glass_alpha = 0.14f + 0.05f * flicker;
    glColor4f(1.0f, 0.85f, 0.55f, glass_alpha);
    glBegin(GL_QUAD_STRIP);
    for (int step = 0; step <= 24; step++) {
        float angle = static_cast<float>(step) * (2.0f * pi_value / 24.0f);
        float circle_x = std::cos(angle) * lantern_radius * 0.95f;
        float circle_z = std::sin(angle) * lantern_radius * 0.95f;
        glVertex3f(circle_x, 0.015f, circle_z);
        glVertex3f(circle_x, lantern_height - 0.015f, circle_z);
    }
    glEnd();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // restore depth test and lighting
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}
