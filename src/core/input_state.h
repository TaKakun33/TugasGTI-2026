#pragma once

#include "core/game_config.h"

// tracks live polled movement keys so inputs can never get stuck
class InputState {
private:
    // live directional flags refreshed directly from glfw every frame
    bool move_forward;
    bool move_backward;
    bool move_left;
    bool move_right;

public:
    // constructor
    InputState();

    // polling and reset methods
    void pollWindow(GLFWwindow *window);
    void clearAll();

    // manual setters for automated testing and scripted demos
    void setMoveForward(bool active);
    void setMoveBackward(bool active);
    void setMoveLeft(bool active);
    void setMoveRight(bool active);

    // query methods
    bool isMovingForward() const;
    bool isMovingBackward() const;
    bool isMovingLeft() const;
    bool isMovingRight() const;
};
