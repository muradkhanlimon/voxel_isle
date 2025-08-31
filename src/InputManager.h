#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <vector>
#include "IInputListener.h" // Include the new interface

// A simple struct to hold the state of movement keys.
// Polling is still useful for continuous actions like movement.
struct InputState {
    bool forward = false;
    bool back = false;
    bool left = false;
    bool right = false;
    bool sprinting = false;
};

// A static class to manage all GLUT input callbacks and state.
// It broadcasts events to registered listeners.
class InputManager {
public:
    // Callback functions (remain the same)
    static void keyboardDown(unsigned char key, int x, int y);
    static void keyboardUp(unsigned char key, int x, int y);
    static void specialKeyDown(int key, int x, int y);
    static void specialKeyUp(int key, int x, int y);
    static void passiveMouseMove(int x, int y);
    static void mouseWheel(int wheel, int direction, int x, int y);

    // Listener registration
    static void registerListener(IInputListener* listener);
    static void unregisterListener(IInputListener* listener);

    // Accessor for the polled state (for player movement)
    static const InputState& getInputState();

private:
    static InputState m_inputState;
    static std::vector<IInputListener*> s_listeners;
};

#endif // INPUT_MANAGER_H
