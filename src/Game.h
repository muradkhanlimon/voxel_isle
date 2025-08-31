#ifndef GAME_H
#define GAME_H

#include <vector>
#include "Player.h"
#include "Camera.h"
#include "World.h"
#include "InputManager.h"

// Struct to manage dynamic lights
struct PointLight {
    bool isEnabled = false;
    Vector3 position;
};

class Game : public IInputListener {
public:
    Game();
    void run(int argc, char** argv);

    void onSpecialKeyDown(int key) override;
    void onKeyDown(unsigned char key) override;

    static Game* getInstance();

private:
    void init();
    void update();
    void render();
    void renderUI();
    void renderSky(); // CORRECTED: Added missing function declaration

    void drawText(const std::string& text, float x, float y);

    static void render_wrapper();
    static void update_wrapper(int value);
    static void reshape_wrapper(int width, int height);

    Player m_player;
    Camera m_camera;
    World m_world;

    bool m_isMouseLocked;

    int m_lighthousesActivated;
    int m_lighthousesTotal;

    // Data for stars and lights
    std::vector<Vector3> m_stars;
    std::vector<PointLight> m_pointLights;

    static Game* s_instance;
};

#endif // GAME_H
