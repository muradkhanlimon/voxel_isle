#include "InputManager.h"
#include <GL/freeglut.h>
#include <algorithm> // For std::find

// Initialize static members
InputState InputManager::m_inputState;
std::vector<IInputListener*> InputManager::s_listeners;

void InputManager::registerListener(IInputListener* listener) {
    s_listeners.push_back(listener);
}

void InputManager::unregisterListener(IInputListener* listener) {
    auto it = std::find(s_listeners.begin(), s_listeners.end(), listener);
    if (it != s_listeners.end()) {
        s_listeners.erase(it);
    }
}

const InputState& InputManager::getInputState() {
    return m_inputState;
}

void InputManager::keyboardDown(unsigned char key, int x, int y) {
    switch (key) {
        case 'w': case 'W': m_inputState.forward = true; break;
        case 's': case 'S': m_inputState.back = true; break;
        case 'a': case 'A': m_inputState.left = true; break;
        case 'd': case 'D': m_inputState.right = true; break;
    }

    for (auto* listener : s_listeners) {
        listener->onKeyDown(key);
    }
}

void InputManager::keyboardUp(unsigned char key, int x, int y) {
    switch (key) {
        case 'w': case 'W': m_inputState.forward = false; break;
        case 's': case 'S': m_inputState.back = false; break;
        case 'a': case 'A': m_inputState.left = false; break;
        case 'd': case 'D': m_inputState.right = false; break;
    }

    for (auto* listener : s_listeners) {
        listener->onKeyUp(key);
    }
}

void InputManager::specialKeyDown(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_SHIFT_L:
        case GLUT_KEY_SHIFT_R:
            m_inputState.sprinting = true;
            break;
    }

    for (auto* listener : s_listeners) {
        listener->onSpecialKeyDown(key);
    }
}

void InputManager::specialKeyUp(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_SHIFT_L:
        case GLUT_KEY_SHIFT_R:
            m_inputState.sprinting = false;
            break;
    }

    for (auto* listener : s_listeners) {
        listener->onSpecialKeyUp(key);
    }
}

void InputManager::passiveMouseMove(int x, int y) {
    int centerX = glutGet(GLUT_WINDOW_WIDTH) / 2;
    int centerY = glutGet(GLUT_WINDOW_HEIGHT) / 2;
    int dx = x - centerX;
    int dy = y - centerY;

    if (dx != 0 || dy != 0) {
        for (auto* listener : s_listeners) {
            listener->onMouseMove(dx, dy);
        }
        // Only warp the pointer if the cursor is hidden (controlled by the Game class)
        if (glutGet(GLUT_WINDOW_CURSOR) == GLUT_CURSOR_NONE) {
            glutWarpPointer(centerX, centerY);
        }
    }
}

void InputManager::mouseWheel(int wheel, int direction, int x, int y) {
    for (auto* listener : s_listeners) {
        listener->onMouseWheel(direction);
    }
}
