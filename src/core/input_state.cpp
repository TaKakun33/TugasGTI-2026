#include "core/input_state.h"

// constructor

// InputState::InputState()
// └── starts with all movement flags cleared
InputState::InputState()
    : move_forward(false),
      move_backward(false),
      move_left(false),
      move_right(false) {
}

// polling and reset methods

// void InputState::pollWindow(GLFWwindow *window)
// └── queries real-time key state directly from glfw so keys can never stick
void InputState::pollWindow(GLFWwindow *window) {
    if (!window) {
        clearAll();
        return;
    }

    move_forward = glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS;
    move_backward = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS;
    move_left = glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS;
    move_right = glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS;
}

// void InputState::clearAll()
// └── clears all directional flags on reset or window focus loss
void InputState::clearAll() {
    move_forward = false;
    move_backward = false;
    move_left = false;
    move_right = false;
}

// manual setters for automated testing and scripted demos

// void InputState::setMoveForward(bool active)
// └── sets forward movement flag directly
void InputState::setMoveForward(bool active) {
    move_forward = active;
}

// void InputState::setMoveBackward(bool active)
// └── sets backward movement flag directly
void InputState::setMoveBackward(bool active) {
    move_backward = active;
}

// void InputState::setMoveLeft(bool active)
// └── sets left strafe movement flag directly
void InputState::setMoveLeft(bool active) {
    move_left = active;
}

// void InputState::setMoveRight(bool active)
// └── sets right strafe movement flag directly
void InputState::setMoveRight(bool active) {
    move_right = active;
}

// query methods

// bool InputState::isMovingForward() const
// └── returns true when moving forward
bool InputState::isMovingForward() const {
    return move_forward;
}

// bool InputState::isMovingBackward() const
// └── returns true when moving backward
bool InputState::isMovingBackward() const {
    return move_backward;
}

// bool InputState::isMovingLeft() const
// └── returns true when strafing left
bool InputState::isMovingLeft() const {
    return move_left;
}

// bool InputState::isMovingRight() const
// └── returns true when strafing right
bool InputState::isMovingRight() const {
    return move_right;
}
