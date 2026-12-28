#pragma once

#include "core/game_config.h"
#include "core/input_state.h"
#include "entities/enemy_manager.h"
#include "entities/lantern.h"
#include "entities/player.h"
#include "entities/weapon.h"
#include "rendering/hud_renderer.h"
#include "rendering/texture_manager.h"
#include "rendering/world_renderer.h"
#include "world/game_map.h"

// owns the glfw window, main delta_time loop, input callbacks, and all game subsystems
class GameEngine {
private:
    // owned glfw window handle
    GLFWwindow *window;

    // logical window and physical framebuffer sizes
    int window_width;
    int window_height;
    int framebuffer_width;
    int framebuffer_height;

    // raw mouse state for smooth first-person aiming
    bool is_mouse_captured;
    bool first_mouse_sample;
    double last_mouse_x;
    double last_mouse_y;

    // smoothed hud fps readout and hit-marker timer
    float smoothed_fps;
    float hit_marker_timer;

    // optional automated demo-test mode for live on-screen verification
    bool demo_mode;
    std::string demo_output_dir;
    float demo_elapsed;
    int demo_shot_index;
    bool skip_fps_sample;

    // composed game subsystems
    InputState input_state;
    GameMap game_map;
    Player player;
    Weapon weapon;
    Lantern lantern;
    EnemyManager enemy_manager;
    TextureManager texture_manager;
    WorldRenderer world_renderer;
    HudRenderer hud_renderer;

    // private helpers
    bool isGameplayFrozen() const;
    void fireWeapon();
    void setMouseCaptured(bool captured);
    void updateFrame(float delta_time);
    void renderFrame();
    void updateDemoScript(float delta_time);
    void saveScreenshotPpm(const char *file_path) const;

    // event handlers invoked from static glfw callbacks
    void handleFramebufferResize(int width, int height);
    void handleKeyEvent(int key, int action);
    void handleMouseButton(int button, int action);
    void handleCursorPosition(double pos_x, double pos_y);
    void handleWindowFocus(int focused);

    // static glfw callback forwarders
    static GameEngine *fromWindow(GLFWwindow *window);
    static void framebufferSizeCallback(GLFWwindow *window, int width, int height);
    static void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
    static void mouseButtonCallback(GLFWwindow *window, int button, int action, int mods);
    static void cursorPosCallback(GLFWwindow *window, double pos_x, double pos_y);
    static void windowFocusCallback(GLFWwindow *window, int focused);

public:
    // constructor and destructor
    GameEngine();
    ~GameEngine();

    // prevent copying
    GameEngine(const GameEngine &) = delete;
    GameEngine &operator=(const GameEngine &) = delete;

    // lifecycle and configuration methods
    void enableDemoMode(const std::string &output_dir);
    bool initialize();
    void resetGame();
    void run();
};
