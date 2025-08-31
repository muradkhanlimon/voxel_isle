#include "Game.h"
#include <GL/freeglut.h>
#include <string>
#include <vector>
#include <iostream>
#include <cmath>
#include <cstddef>

Game* Game::s_instance = nullptr;

Game::Game()
    : m_isMouseLocked(true), m_lighthousesActivated(0), m_lighthousesTotal(3)
{
    s_instance = this;
}

Game* Game::getInstance() {
    return s_instance;
}

void Game::run(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutGameModeString("@2:1920x1080:32");
    if (glutGameModeGet(GLUT_GAME_MODE_POSSIBLE)) {
        glutEnterGameMode();
    } else {
        std::cerr << "The requested game mode is not available." << std::endl;
        glutInitWindowSize(1280, 720);
	    glutCreateWindow("Voxel Isle (Fallback Window)");
    }
    init();

    glutDisplayFunc(render_wrapper);
    glutReshapeFunc(reshape_wrapper);
    glutTimerFunc(16, update_wrapper, 0);
    glutKeyboardFunc(InputManager::keyboardDown);
    glutKeyboardUpFunc(InputManager::keyboardUp);
    glutSpecialFunc(InputManager::specialKeyDown);
    glutSpecialUpFunc(InputManager::specialKeyUp);
    glutPassiveMotionFunc(InputManager::passiveMouseMove);
    glutMouseWheelFunc(InputManager::mouseWheel);

    if (m_isMouseLocked) {
        glutSetCursor(GLUT_CURSOR_NONE);
    }
    glutMainLoop();
}

void Game::init() {
    GLfloat bgColor[] = {0.05f, 0.05f, 0.15f, 1.0f};
    glClearColor(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogfv(GL_FOG_COLOR, bgColor);
    glFogf(GL_FOG_DENSITY, 0.01f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    GLfloat ambientLight[] = { 0.1f, 0.1f, 0.15f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);
    GLfloat diffuseLight[] = { 0.3f, 0.3f, 0.4f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
    GLfloat light_position[] = { 0.5f, 1.0f, 0.5f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    m_world.init();
    m_player.init();

    m_stars.resize(300);
    for(auto& star : m_stars) {
        float theta = (rand() / (float)RAND_MAX) * 2.0f * 3.14159f;
        float phi = acos(2.0f * (rand() / (float)RAND_MAX) - 1.0f);
        star.x = 100.0f * sin(phi) * cos(theta);
        star.y = 100.0f * sin(phi) * sin(theta);
        star.z = 100.0f * cos(phi);
    }
    m_pointLights.resize(m_lighthousesTotal);

    InputManager::registerListener(this);
    InputManager::registerListener(&m_camera);
    InputManager::registerListener(&m_player);
}

void Game::onKeyDown(unsigned char key) {
    if (key == 27) {
        glutLeaveGameMode();
        exit(0);
    }
}

void Game::onSpecialKeyDown(int key) {
    if (key == GLUT_KEY_CTRL_L || key == GLUT_KEY_CTRL_R) {
        m_isMouseLocked = !m_isMouseLocked;
        if (m_isMouseLocked) {
            glutSetCursor(GLUT_CURSOR_NONE);
            glutWarpPointer(glutGet(GLUT_WINDOW_WIDTH) / 2, glutGet(GLUT_WINDOW_HEIGHT) / 2);
            InputManager::registerListener(&m_camera);
        } else {
            glutSetCursor(GLUT_CURSOR_INHERIT);
            InputManager::unregisterListener(&m_camera);
        }
    }
}

void Game::update() {
    GameObject* activatedObject = m_player.update(InputManager::getInputState(), m_world, m_camera.getCurrentTheta());
    if (activatedObject) {
        bool lightEnabled = false;
        for(auto& light : m_pointLights) {
            if (!light.isEnabled) {
                light.isEnabled = true;
                light.position = activatedObject->getPosition() + Vector3(0.0f, 2.0f, 0.0f);
                lightEnabled = true;
                break;
            }
        }
        if (lightEnabled) {
             m_lighthousesActivated++;
        }
    }

    if (m_isMouseLocked) {
        m_camera.update(m_player.getPosition());
    }

    m_world.update(0.016f);
}

void Game::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // 1. Set up the camera view
    std::vector<AABB> worldColliders;
    for (const auto& obj : m_world.getGameObjects()) {
        worldColliders.push_back(obj.getBroadPhaseAABB());
    }
    m_camera.applyViewMatrix(worldColliders);

    // 2. Render the skybox "at infinity" before anything else
    renderSky();

    // 3. Set up dynamic point lights for the scene
    for (size_t i = 0; i < m_pointLights.size(); ++i) {
        GLenum lightEnum = GL_LIGHT1 + i;
        if (m_pointLights[i].isEnabled) {
            glEnable(lightEnum);
            GLfloat pos[] = { m_pointLights[i].position.x, m_pointLights[i].position.y, m_pointLights[i].position.z, 1.0f };
            glLightfv(lightEnum, GL_POSITION, pos);
            GLfloat color[] = { 1.0f, 0.8f, 0.5f, 1.0f };
            glLightfv(lightEnum, GL_DIFFUSE, color);
            glLightf(lightEnum, GL_CONSTANT_ATTENUATION, 0.1f);
            glLightf(lightEnum, GL_LINEAR_ATTENUATION, 0.05f);
            glLightf(lightEnum, GL_QUADRATIC_ATTENUATION, 0.01f);
        } else {
            glDisable(lightEnum);
        }
    }

    // 4. Render the main scene
    m_world.render();
    m_player.render();

    // 5. Render the UI
    renderUI();

    glutSwapBuffers();
}

void Game::renderUI() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT));
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glColor3f(1.0f, 1.0f, 1.0f);

    std::string scoreText = "Lighthouses Activated: " + std::to_string(m_lighthousesActivated) + " / " + std::to_string(m_lighthousesTotal);
    drawText(scoreText, 20, glutGet(GLUT_WINDOW_HEIGHT) - 40);

    if (m_lighthousesActivated >= m_lighthousesTotal) {
        std::string winText = "You have brought light back to the isle!";
        int textWidth = glutBitmapLength(GLUT_BITMAP_TIMES_ROMAN_24, (const unsigned char*)winText.c_str());
        drawText(winText, (glutGet(GLUT_WINDOW_WIDTH) - textWidth) / 2, glutGet(GLUT_WINDOW_HEIGHT) / 2);
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void Game::renderSky() {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    GLfloat viewMatrix[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, viewMatrix);
    viewMatrix[12] = 0;
    viewMatrix[13] = 0;
    viewMatrix[14] = 0;
    glLoadMatrixf(viewMatrix);

    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);

    // --- CORRECTED: Use glDepthMask to prevent sky from overwriting scene depth ---
    glDepthMask(GL_FALSE);

    float d = 1.0f;

    glBegin(GL_QUADS);
        glColor3f(0.0f, 0.0f, 0.05f);
        glVertex3f(-d, d, -d); glVertex3f(d, d, -d); glVertex3f(d, d, d); glVertex3f(-d, d, d);
        glColor3f(0.1f, 0.05f, 0.2f);
        glVertex3f(-d, -d, -d); glVertex3f(d, -d, -d); glVertex3f(d, -d, d); glVertex3f(-d, -d, d);
        glColor3f(0.0f, 0.0f, 0.05f); glVertex3f(-d, d, -d); glVertex3f(d, d, -d);
        glColor3f(0.1f, 0.05f, 0.2f); glVertex3f(d, -d, -d); glVertex3f(-d, -d, -d);
        glColor3f(0.0f, 0.0f, 0.05f); glVertex3f(-d, d, d); glVertex3f(d, d, d);
        glColor3f(0.1f, 0.05f, 0.2f); glVertex3f(d, -d, d); glVertex3f(-d, -d, d);
        glColor3f(0.0f, 0.0f, 0.05f); glVertex3f(-d, d, -d); glVertex3f(-d, d, d);
        glColor3f(0.1f, 0.05f, 0.2f); glVertex3f(-d, -d, d); glVertex3f(-d, -d, -d);
        glColor3f(0.0f, 0.0f, 0.05f); glVertex3f(d, d, -d); glVertex3f(d, d, d);
        glColor3f(0.1f, 0.05f, 0.2f); glVertex3f(d, -d, d); glVertex3f(d, -d, -d);
    glEnd();

    glPointSize(2.0f);
    glBegin(GL_POINTS);
    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    for (size_t i = 0; i < m_stars.size(); ++i) {
        float twinkle = (sin(time * 0.5f + i) + 1.0f) / 2.0f;
        twinkle = 0.5f + twinkle * 0.5f;
        glColor3f(twinkle, twinkle, twinkle * 0.8f);
        glVertex3f(m_stars[i].x, m_stars[i].y, m_stars[i].z);
    }
    glEnd();

    // --- CORRECTED: Re-enable depth writing for the rest of the scene ---
    glDepthMask(GL_TRUE);

    glPopMatrix();

    glEnable(GL_FOG);
    glEnable(GL_LIGHTING);
}

void Game::drawText(const std::string& text, float x, float y) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
    }
}

void Game::render_wrapper() { if (s_instance) s_instance->render(); }
void Game::update_wrapper(int value) { if (s_instance) { s_instance->update(); glutPostRedisplay(); glutTimerFunc(16, update_wrapper, 0); } }
void Game::reshape_wrapper(int width, int height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, (float)width / height, 0.1f, 200.0f);
    glMatrixMode(GL_MODELVIEW);
}
