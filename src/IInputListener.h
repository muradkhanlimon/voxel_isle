#ifndef I_INPUT_LISTENER_H
#define I_INPUT_LISTENER_H

// An interface for classes that want to receive input events.
// A listener can choose to implement only the methods it cares about.
class IInputListener {
public:
    // Virtual destructor is crucial for interfaces
    virtual ~IInputListener() {}

    // --- Keyboard Events ---
    // Called once when a key is pressed
    virtual void onKeyDown(unsigned char key) {}
    // Called once when a key is released
    virtual void onKeyUp(unsigned char key) {}
    // Called once when a special key (e.g., Shift, Ctrl, Arrow Keys) is pressed
    virtual void onSpecialKeyDown(int key) {}
    // Called once when a special key is released
    virtual void onSpecialKeyUp(int key) {}

    // --- Mouse Events ---
    // Called every frame the mouse moves
    virtual void onMouseMove(int dx, int dy) {}
    // Called when the mouse wheel is scrolled
    virtual void onMouseWheel(int direction) {}
};

#endif // I_INPUT_LISTENER_H
