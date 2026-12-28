#include "core/game_engine.h"

// constructor and destructor

// GameEngine::GameEngine()
// └── initializes window handles, mouse state, and demo flags
GameEngine::GameEngine()
    : window(nullptr),
      window_width(default_window_width),
      window_height(default_window_height),
      framebuffer_width(default_window_width),
      framebuffer_height(default_window_height),
      is_mouse_captured(true),
      first_mouse_sample(true),
      last_mouse_x(0.0),
      last_mouse_y(0.0),
      smoothed_fps(60.0f),
      hit_marker_timer(0.0f),
      demo_mode(false),
      demo_elapsed(0.0f),
      demo_shot_index(0),
      skip_fps_sample(false) {
}

// GameEngine::~GameEngine()
// └── destroys the glfw window and terminates glfw cleanly
GameEngine::~GameEngine() {
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    glfwTerminate();
}

// lifecycle and configuration methods

// void GameEngine::enableDemoMode(const std::string &output_dir)
// └── enables a scripted live on-screen walkthrough that saves screenshots and prints fps
void GameEngine::enableDemoMode(const std::string &output_dir) {
    demo_mode = true;
    demo_output_dir = output_dir;
    demo_elapsed = 0.0f;
    demo_shot_index = 0;
}

// bool GameEngine::initialize()
// └── creates the glfw window with opengl 2.1, enables vsync, loads textures, and starts game
bool GameEngine::initialize() {
    if (!glfwInit()) {
        std::fprintf(stderr, "failed to initialize glfw\n");
        return false;
    }

    // request compatibility-profile opengl 2.1 for fixed-function rendering
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    window = glfwCreateWindow(window_width, window_height, "Imagine Getting Noclipped", nullptr, nullptr);
    if (!window) {
        std::fprintf(stderr, "failed to create glfw window\n");
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    // enable vsync for tear-free smooth frame pacing
    glfwSwapInterval(1);

    // query actual retina framebuffer size for crisp rendering
    glfwGetFramebufferSize(window, &framebuffer_width, &framebuffer_height);
    glViewport(0, 0, framebuffer_width, framebuffer_height);

    // attach this engine instance and register all glfw callbacks
    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, GameEngine::framebufferSizeCallback);
    glfwSetKeyCallback(window, GameEngine::keyCallback);
    glfwSetMouseButtonCallback(window, GameEngine::mouseButtonCallback);
    glfwSetCursorPosCallback(window, GameEngine::cursorPosCallback);
    glfwSetWindowFocusCallback(window, GameEngine::windowFocusCallback);

    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    texture_manager.loadAll();
    resetGame();

    if (demo_mode) {
        setMouseCaptured(false);
    }

    return true;
}

// void GameEngine::resetGame()
// └── resets player, weapon, lantern, input, map, enemies, and mouse lock for a fresh run
void GameEngine::resetGame() {
    input_state.clearAll();
    player.reset();
    weapon.reset();
    lantern.reset();
    hit_marker_timer = 0.0f;
    game_map.generate();

    // orient the player toward the first open corridor adjacent to the spawn room
    if (!game_map.isWall(3, 1)) {
        player.setYawAngle(0.0f);
    } else if (!game_map.isWall(1, 3)) {
        player.setYawAngle(90.0f);
    } else if (!game_map.isWall(2, 3)) {
        player.setYawAngle(65.0f);
    } else {
        player.setYawAngle(45.0f);
    }

    enemy_manager.spawnEnemies(game_map, player);
    if (!demo_mode) {
        setMouseCaptured(true);
    }
}

// void GameEngine::run()
// └── runs the high-precision delta_time main loop until the window closes
void GameEngine::run() {
    double previous_time = glfwGetTime();
    int frame_count = 0;
    float min_fps = 10000.0f;
    float max_fps = 0.0f;
    double total_time = 0.0;

    while (!glfwWindowShouldClose(window)) {
        double current_time = glfwGetTime();
        float raw_delta = static_cast<float>(current_time - previous_time);
        previous_time = current_time;
        float delta_time = std::min(raw_delta, max_delta_time);

        if (raw_delta > 0.0001f && !skip_fps_sample) {
            float instant_fps = 1.0f / raw_delta;
            smoothed_fps += (instant_fps - smoothed_fps) * 0.1f;
            if (frame_count > 3) {
                min_fps = std::min(min_fps, instant_fps);
                max_fps = std::max(max_fps, instant_fps);
            }
            total_time += raw_delta;
        }
        skip_fps_sample = false;
        frame_count++;

        glfwPollEvents();

        if (demo_mode) {
            updateDemoScript(delta_time);
        } else {
            // poll real-time movement keys directly so nothing can ever get stuck
            input_state.pollWindow(window);
        }

        updateFrame(delta_time);
        renderFrame();
        glfwSwapBuffers(window);

        if (demo_mode && demo_elapsed >= 3.0f) {
            break;
        }
    }

    if (demo_mode && frame_count > 0 && total_time > 0.0) {
        float avg_fps = static_cast<float>(frame_count / total_time);
        std::printf("demo finished: frames=%d avg_fps=%.1f min_fps=%.1f max_fps=%.1f\n", frame_count, avg_fps, min_fps, max_fps);
    }
}

// private helpers

// bool GameEngine::isGameplayFrozen() const
// └── returns true after death or victory so player and enemies stop moving
bool GameEngine::isGameplayFrozen() const {
    return player.isDead() || enemy_manager.countAlive() == 0;
}

// void GameEngine::fireWeapon()
// └── attempts to fire the pistol and flashes the hit-marker when a shot hits an enemy
void GameEngine::fireWeapon() {
    if (weapon.tryFire()) {
        if (enemy_manager.processShot(player, game_map)) {
            hit_marker_timer = 0.22f;
        }
    }
}

// void GameEngine::setMouseCaptured(bool captured)
// └── toggles raw disabled cursor mode for stutter-free fps aiming
void GameEngine::setMouseCaptured(bool captured) {
    is_mouse_captured = captured;
    first_mouse_sample = true;

    if (window) {
        glfwSetInputMode(window, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }
}

// void GameEngine::updateFrame(float delta_time)
// └── advances simulation subsystems by delta_time seconds
void GameEngine::updateFrame(float delta_time) {
    lantern.update(delta_time);
    weapon.update(delta_time);
    player.updateDamageFlash(delta_time);

    if (hit_marker_timer > 0.0f) {
        hit_marker_timer -= delta_time;
        if (hit_marker_timer < 0.0f) {
            hit_marker_timer = 0.0f;
        }
    }

    if (!isGameplayFrozen()) {
        player.update(input_state, game_map, delta_time);
        enemy_manager.updateAll(game_map, player, delta_time);
    }
}

// void GameEngine::renderFrame()
// └── renders the 3d world with lantern lighting before overlays and hud
void GameEngine::renderFrame() {
    if (lantern.isEnabled()) {
        glClearColor(0.05f, 0.04f, 0.03f, 1.0f);
    } else {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 1. position camera and apply world lighting, muzzle flash, and fog before drawing geometry
    world_renderer.applyCamera(player, framebuffer_width, framebuffer_height);
    lantern.applyLightingAndFog(player);
    weapon.applyMuzzleFlashLight(player);

    // 2. draw 3d world geometry and enemies
    world_renderer.drawFloorAndCeiling(game_map, texture_manager);
    world_renderer.drawMaze(game_map, texture_manager);
    enemy_manager.drawAll(player, lantern, texture_manager.getTexture(TextureId::enemy));

    // 3. disable fog before drawing first-person overlays and 2d hud
    glDisable(GL_FOG);
    lantern.drawOverlay(framebuffer_width, framebuffer_height, player.getWalkBobPhase(), player.getWalkBobAmount());
    weapon.drawOverlay(framebuffer_width, framebuffer_height, player.getWalkBobPhase(), player.getWalkBobAmount());

    float ui_scale = static_cast<float>(framebuffer_width) / static_cast<float>(window_width > 0 ? window_width : 1);
    bool is_victory = !player.isDead() && enemy_manager.countAlive() == 0;
    hud_renderer.draw(
        framebuffer_width,
        framebuffer_height,
        ui_scale,
        game_map,
        player,
        weapon,
        enemy_manager,
        lantern.isEnabled(),
        hit_marker_timer,
        smoothed_fps,
        is_victory
    );
}

// void GameEngine::updateDemoScript(float delta_time)
// └── drives a smooth scripted walkthrough simulating mouse look + wasd + shooting
void GameEngine::updateDemoScript(float delta_time) {
    demo_elapsed += delta_time;

    input_state.clearAll();
    if (demo_elapsed < 1.2f) {
        input_state.setMoveForward(true);
        player.rotateLook(35.0f * delta_time, 10.0f * std::sin(demo_elapsed * 2.5f) * delta_time);
    } else if (demo_elapsed < 2.2f) {
        input_state.setMoveForward(true);
        input_state.setMoveRight(true);
        player.rotateLook(-50.0f * delta_time, -8.0f * delta_time);
        if (demo_shot_index == 1) {
            fireWeapon();
        }
    } else {
        input_state.setMoveLeft(true);
        player.rotateLook(25.0f * delta_time, 0.0f);
    }

    // toggle minimap mid-demo so screenshots verify it visually
    if (demo_shot_index == 0 && demo_elapsed >= 0.4f) {
        saveScreenshotPpm((demo_output_dir + "/frame_1_start.ppm").c_str());
        demo_shot_index = 1;
    } else if (demo_shot_index == 1 && demo_elapsed >= 1.25f) {
        hud_renderer.toggleMinimap();
        fireWeapon();
        demo_shot_index = 2;
    } else if (demo_shot_index == 2 && demo_elapsed >= 1.32f) {
        saveScreenshotPpm((demo_output_dir + "/frame_2_action_minimap.ppm").c_str());
        demo_shot_index = 3;
    } else if (demo_shot_index == 3 && demo_elapsed >= 2.2f) {
        lantern.toggle();
        demo_shot_index = 4;
    } else if (demo_shot_index == 4 && demo_elapsed >= 2.35f) {
        saveScreenshotPpm((demo_output_dir + "/frame_3_lantern_off.ppm").c_str());
        lantern.toggle();
        demo_shot_index = 5;
    } else if (demo_shot_index == 5 && demo_elapsed >= 2.8f) {
        saveScreenshotPpm((demo_output_dir + "/frame_4_final.ppm").c_str());
        demo_shot_index = 6;
    }
}

// void GameEngine::saveScreenshotPpm(const char *file_path) const
// └── reads the current opengl framebuffer and writes it as a binary ppm image
void GameEngine::saveScreenshotPpm(const char *file_path) const {
    if (framebuffer_width <= 0 || framebuffer_height <= 0) {
        return;
    }

    size_t row_bytes = static_cast<size_t>(framebuffer_width) * 3;
    std::vector<unsigned char> pixels(row_bytes * static_cast<size_t>(framebuffer_height));
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, framebuffer_width, framebuffer_height, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    FILE *file = std::fopen(file_path, "wb");
    if (!file) {
        std::fprintf(stderr, "failed to save screenshot: %s\n", file_path);
        return;
    }

    std::fprintf(file, "P6\n%d %d\n255\n", framebuffer_width, framebuffer_height);
    // flip rows vertically because opengl origin is bottom-left
    for (int row = framebuffer_height - 1; row >= 0; row--) {
        std::fwrite(pixels.data() + static_cast<size_t>(row) * row_bytes, 1, row_bytes, file);
    }
    std::fclose(file);
    // exclude disk write frame from min_fps stats
    const_cast<GameEngine *>(this)->skip_fps_sample = true;
}

// event handlers invoked from static glfw callbacks

// void GameEngine::handleFramebufferResize(int width, int height)
// └── keeps framebuffer dimensions clamped and updates the opengl viewport
void GameEngine::handleFramebufferResize(int width, int height) {
    framebuffer_width = width > 0 ? width : 1;
    framebuffer_height = height > 0 ? height : 1;
    glViewport(0, 0, framebuffer_width, framebuffer_height);
}

// void GameEngine::handleKeyEvent(int key, int action)
// └── handles one-shot keyboard actions (quit, restart, lantern, minimap, cursor, shoot)
void GameEngine::handleKeyEvent(int key, int action) {
    if (action != GLFW_PRESS) {
        return;
    }

    if (key == GLFW_KEY_ESCAPE || key == GLFW_KEY_Q) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    } else if (key == GLFW_KEY_TAB) {
        setMouseCaptured(!is_mouse_captured);
    } else if (key == GLFW_KEY_R) {
        resetGame();
    } else if (key == GLFW_KEY_F) {
        lantern.toggle();
    } else if (key == GLFW_KEY_M) {
        hud_renderer.toggleMinimap();
    } else if (key == GLFW_KEY_SPACE && !isGameplayFrozen()) {
        fireWeapon();
    }
}

// void GameEngine::handleMouseButton(int button, int action)
// └── re-locks cursor if unlocked, otherwise shoots on left mouse button press
void GameEngine::handleMouseButton(int button, int action) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS && !isGameplayFrozen()) {
        if (!is_mouse_captured) {
            setMouseCaptured(true);
            return;
        }
        fireWeapon();
    }
}

// void GameEngine::handleCursorPosition(double pos_x, double pos_y)
// └── converts continuous raw mouse movement into smooth yaw and pitch deltas
void GameEngine::handleCursorPosition(double pos_x, double pos_y) {
    if (!is_mouse_captured || isGameplayFrozen()) {
        return;
    }

    if (first_mouse_sample) {
        last_mouse_x = pos_x;
        last_mouse_y = pos_y;
        first_mouse_sample = false;
        return;
    }

    double delta_x = pos_x - last_mouse_x;
    double delta_y = pos_y - last_mouse_y;
    last_mouse_x = pos_x;
    last_mouse_y = pos_y;

    player.rotateLook(
        static_cast<float>(delta_x) * mouse_sensitivity,
        static_cast<float>(-delta_y) * mouse_sensitivity
    );
}

// void GameEngine::handleWindowFocus(int focused)
// └── clears held keys on focus loss and prevents jump on refocus
void GameEngine::handleWindowFocus(int focused) {
    if (!focused) {
        input_state.clearAll();
        first_mouse_sample = true;
    } else {
        first_mouse_sample = true;
    }
}

// static glfw callback forwarders

// GameEngine *GameEngine::fromWindow(GLFWwindow *window)
// └── retrieves the GameEngine pointer attached to the glfw window
GameEngine *GameEngine::fromWindow(GLFWwindow *window) {
    return static_cast<GameEngine *>(glfwGetWindowUserPointer(window));
}

// void GameEngine::framebufferSizeCallback(GLFWwindow *window, int width, int height)
// └── forwards framebuffer resize events to GameEngine
void GameEngine::framebufferSizeCallback(GLFWwindow *window, int width, int height) {
    GameEngine *engine = fromWindow(window);
    if (engine) {
        engine->handleFramebufferResize(width, height);
    }
}

// void GameEngine::keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
// └── forwards key press events to GameEngine
void GameEngine::keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    (void)scancode;
    (void)mods;
    GameEngine *engine = fromWindow(window);
    if (engine) {
        engine->handleKeyEvent(key, action);
    }
}

// void GameEngine::mouseButtonCallback(GLFWwindow *window, int button, int action, int mods)
// └── forwards mouse click events to GameEngine
void GameEngine::mouseButtonCallback(GLFWwindow *window, int button, int action, int mods) {
    (void)mods;
    GameEngine *engine = fromWindow(window);
    if (engine) {
        engine->handleMouseButton(button, action);
    }
}

// void GameEngine::cursorPosCallback(GLFWwindow *window, double pos_x, double pos_y)
// └── forwards raw cursor motion events to GameEngine
void GameEngine::cursorPosCallback(GLFWwindow *window, double pos_x, double pos_y) {
    GameEngine *engine = fromWindow(window);
    if (engine) {
        engine->handleCursorPosition(pos_x, pos_y);
    }
}

// void GameEngine::windowFocusCallback(GLFWwindow *window, int focused)
// └── forwards window focus changes to GameEngine
void GameEngine::windowFocusCallback(GLFWwindow *window, int focused) {
    GameEngine *engine = fromWindow(window);
    if (engine) {
        engine->handleWindowFocus(focused);
    }
}
