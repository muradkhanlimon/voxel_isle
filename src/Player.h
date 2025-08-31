#ifndef PLAYER_H
#define PLAYER_H

#include "Vector3.h"
#include "AABB.h"
#include "World.h"
#include "InputManager.h"
#include "VoxelModel.h"
#include "IInputListener.h"

class Player : public IInputListener {
public:
    Player();
    void init();
    // MODIFIED: Returns a pointer to the activated object, or nullptr
    GameObject* update(const InputState& input, World& world, float cameraTheta);
    void render() const;

    void onKeyDown(unsigned char key) override;

    const Vector3& getPosition() const;

private:
    void jump();
    bool checkCollision(const AABB& a, const AABB& b) const;

    Vector3 m_position;
    Vector3 m_velocity;
    float m_rotationY;
    bool m_onGround;

    VoxelModel m_model;
    AABB m_collider;

    static const float GRAVITY;
    static const float MOVE_SPEED;
    static const float SPRINT_MULTIPLIER;
    static const float JUMP_STRENGTH;
    static const float PI;
};

#endif // PLAYER_H
