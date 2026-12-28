#include "entities/weapon.h"

#include "rendering/primitive_mesh.h"

// constructor

// Weapon::Weapon()
// └── starts with the pistol idle and ready to shoot
Weapon::Weapon() : is_firing(false), fire_timer(0.0f), cooldown_timer(0.0f) {
}

// state methods

// void Weapon::reset()
// └── clears any active shot animation or cooldown
void Weapon::reset() {
    is_firing = false;
    fire_timer = 0.0f;
    cooldown_timer = 0.0f;
}

// bool Weapon::tryFire()
// └── starts a shot if cooldown is finished and returns true when fired
bool Weapon::tryFire() {
    // block firing while waiting for cooldown
    if (cooldown_timer > 0.0f) {
        return false;
    }

    is_firing = true;
    fire_timer = 0.0f;
    cooldown_timer = gun_cooldown_duration;
    return true;
}

// void Weapon::update(float delta_time)
// └── advances recoil animation timer and decrements shot cooldown
void Weapon::update(float delta_time) {
    if (is_firing) {
        fire_timer += delta_time;
        if (fire_timer >= gun_fire_duration) {
            is_firing = false;
            fire_timer = 0.0f;
        }
    }

    if (cooldown_timer > 0.0f) {
        cooldown_timer -= delta_time;
        if (cooldown_timer < 0.0f) {
            cooldown_timer = 0.0f;
        }
    }
}

// getters

// bool Weapon::isFiring() const
// └── returns true while the pistol firing animation is active
bool Weapon::isFiring() const {
    return is_firing;
}

// bool Weapon::isMuzzleFlashActive() const
// └── returns true during the initial flash window right after firing
bool Weapon::isMuzzleFlashActive() const {
    return is_firing && fire_timer < muzzle_flash_duration;
}

// rendering methods

// void Weapon::applyMuzzleFlashLight(const Player &player) const
// └── flashes a bright warm point light on GL_LIGHT1 during muzzle flash frames
void Weapon::applyMuzzleFlashLight(const Player &player) const {
    if (!isMuzzleFlashActive()) {
        glDisable(GL_LIGHT1);
        return;
    }

    glEnable(GL_LIGHT1);
    GLfloat light_position[4] = {player.getX(), player.getY(), player.getZ(), 1.0f};
    GLfloat diffuse[4] = {2.4f, 1.8f, 0.7f, 1.0f};
    GLfloat specular[4] = {1.0f, 0.7f, 0.3f, 1.0f};
    GLfloat ambient[4] = {0.1f, 0.06f, 0.02f, 1.0f};

    glLightfv(GL_LIGHT1, GL_POSITION, light_position);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT1, GL_AMBIENT, ambient);
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.4f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.18f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.06f);
}

// void Weapon::drawOverlay(int viewport_width, int viewport_height, float bob_phase, float bob_amount) const
// └── renders the pistol model in front of the camera with subtle walk sway
void Weapon::drawOverlay(int viewport_width, int viewport_height, float bob_phase, float bob_amount) const {
    // switch to a tight near-plane projection for the first-person weapon
    glViewport(0, 0, viewport_width, viewport_height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(70.0, static_cast<double>(viewport_width) / static_cast<double>(viewport_height), 0.01, 10.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float sway_x = std::cos(bob_phase) * 0.008f * bob_amount;
    float sway_y = std::sin(bob_phase * 2.0f) * 0.006f * bob_amount;
    glTranslatef(sway_x, sway_y, 0.0f);

    // disable lighting and depth test so the gun never clips into walls
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    drawPistolModel(isMuzzleFlashActive());

    // restore depth test and lighting for subsequent passes
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

// private rendering helper

// void Weapon::drawPistolModel(bool show_muzzle_flash) const
// └── draws the blocky pistol geometry with recoil kick and optional muzzle flash
void Weapon::drawPistolModel(bool show_muzzle_flash) const {
    // push the pistol back along z using a half-sine kick curve
    float recoil_offset_z = 0.0f;
    if (is_firing) {
        float progress = fire_timer / gun_fire_duration;
        recoil_offset_z = std::sin(progress * pi_value) * 0.04f;
    }

    glPushMatrix();
    glTranslatef(0.18f, -0.13f, -0.25f + recoil_offset_z);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // barrel
    glPushMatrix();
    glTranslatef(0.0f, 0.01f, -0.09f);
    glColor3f(0.25f, 0.25f, 0.25f);
    glScalef(0.03f, 0.03f, 0.18f);
    PrimitiveMesh::drawCube(1.0f);
    glPopMatrix();

    // upper receiver body
    glPushMatrix();
    glTranslatef(0.0f, 0.01f, 0.02f);
    glColor3f(0.18f, 0.18f, 0.18f);
    glScalef(0.055f, 0.055f, 0.12f);
    PrimitiveMesh::drawCube(1.0f);
    glPopMatrix();

    // wooden grip
    glPushMatrix();
    glTranslatef(0.0f, -0.055f, 0.06f);
    glColor3f(0.22f, 0.15f, 0.10f);
    glScalef(0.045f, 0.09f, 0.05f);
    PrimitiveMesh::drawCube(1.0f);
    glPopMatrix();

    // trigger guard
    glPushMatrix();
    glTranslatef(0.0f, -0.022f, 0.025f);
    glColor3f(0.20f, 0.20f, 0.20f);
    glScalef(0.012f, 0.025f, 0.04f);
    PrimitiveMesh::drawCube(1.0f);
    glPopMatrix();

    // muzzle flash spheres during the first milliseconds of firing
    if (show_muzzle_flash) {
        glPushMatrix();
        glTranslatef(0.0f, 0.01f, -0.20f);
        glColor4f(1.0f, 0.75f, 0.1f, 0.9f);
        glScalef(0.06f, 0.06f, 0.06f);
        PrimitiveMesh::drawSphere(1.0f, 6, 6);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.01f, -0.21f);
        glColor4f(1.0f, 0.4f, 0.05f, 0.45f);
        glScalef(0.10f, 0.10f, 0.04f);
        PrimitiveMesh::drawSphere(1.0f, 6, 6);
        glPopMatrix();
    }

    glDisable(GL_BLEND);
    glPopMatrix();
}
