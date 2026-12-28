#pragma once

// platform graphics headers
#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#elif defined(__APPLE__)
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#endif

// glfw window and input header
#include <GLFW/glfw3.h>

// standard library headers
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>

// world constants
constexpr int map_width = 50;
constexpr int map_height = 50;
constexpr float cell_size = 2.5f;
constexpr float wall_height = 3.0f;
constexpr float pi_value = 3.14159265f;

// window and timing constants
constexpr int default_window_width = 960;
constexpr int default_window_height = 600;
constexpr float max_delta_time = 0.05f;

// player constants (per-second rates)
constexpr float player_move_speed = 9.0f;
constexpr float mouse_sensitivity = 0.14f;
constexpr float max_pitch_angle = 55.0f;
constexpr float player_collision_radius = 0.25f;
constexpr int player_max_health = 5;
constexpr float damage_flash_decay = 2.4f;

// weapon constants (seconds)
constexpr float gun_fire_duration = 0.14f;
constexpr float gun_cooldown_duration = 0.25f;
constexpr float muzzle_flash_duration = 0.05f;

// enemy constants (per-second rates and seconds)
constexpr int max_enemy_count = 20;
constexpr int enemy_max_health = 3;
constexpr float enemy_move_speed = 5.5f;
constexpr float enemy_sight_range = 10.0f;
constexpr float enemy_attack_range = 0.8f;
constexpr float enemy_attack_cooldown = 1.5f;
constexpr float enemy_collision_radius = 0.35f;
constexpr float enemy_death_duration = 1.5f;
constexpr float enemy_flash_decay = 6.0f;

// texture identifiers
enum class TextureId {
    wall = 0,
    floor = 1,
    ceiling = 2,
    enemy = 3,
    count = 4
};

// angle helper

// inline float degreesToRadians(float degrees)
// └── converts an angle from degrees into radians for trig calls
inline float degreesToRadians(float degrees) {
    // scale by pi over 180
    return degrees * pi_value / 180.0f;
}
