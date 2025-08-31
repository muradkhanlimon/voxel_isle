#include "Player.h"
#include <GL/freeglut.h>
#include <cmath>

const float Player::GRAVITY = -0.015f;
const float Player::MOVE_SPEED = 0.05f;
const float Player::SPRINT_MULTIPLIER = 3.0f;
const float Player::JUMP_STRENGTH = 0.4f;
const float Player::PI = 3.14159265359f;

Player::Player()
    : m_position(2.0f, 0.0f, 2.0f), m_velocity(0,0,0), m_rotationY(0.0f), m_onGround(true)
{}

void Player::init() {
    m_position = Vector3(2.0f, 0.0f, 2.0f);
    m_velocity = Vector3(0,0,0);
    m_onGround = true;
    m_rotationY = 0.0f;

    Vector3 torsoSize(0.8f, 1.0f, 0.4f), torsoPos(0.0f, 1.0f, 0.0f);
    Vector3 headSize(0.6f, 0.6f, 0.6f), headPos(0.0f, torsoPos.y + torsoSize.y, 0.0f);
    Vector3 legSize(0.3f, 1.0f, 0.3f), leftLegPos(-0.2f, 0.0f, 0.0f), rightLegPos(0.2f, 0.0f, 0.0f);
    AABB torsoCollider = {torsoPos, torsoPos + torsoSize}, headCollider = {headPos, headPos + headSize};
    AABB leftLegCollider = {leftLegPos, leftLegPos + legSize}, rightLegCollider = {rightLegPos, rightLegPos + legSize};
    m_collider.min = {-0.4f, 0.0f, -0.2f}; m_collider.max = {0.4f, 2.1f, 0.2f};

    m_model.addVoxel(Voxel(torsoPos + Vector3(0, torsoSize.y/2, 0), torsoSize, {0.1, 0.4, 0.8}), torsoCollider);
    m_model.addVoxel(Voxel(headPos + Vector3(0, headSize.y/2, 0), headSize, {0.9, 0.7, 0.5}), headCollider);
    m_model.addVoxel(Voxel(leftLegPos + Vector3(0, legSize.y/2, 0), legSize, {0.05, 0.2, 0.6}), leftLegCollider);
    m_model.addVoxel(Voxel(rightLegPos + Vector3(0, legSize.y/2, 0), legSize, {0.05, 0.2, 0.6}), rightLegCollider);
    m_model.finalize();
}

const Vector3& Player::getPosition() const {
    return m_position;
}

void Player::onKeyDown(unsigned char key) {
    if (key == ' ') {
        jump();
    }
}

void Player::jump() {
    if (m_onGround) {
        m_velocity.y = JUMP_STRENGTH;
        m_onGround = false;
    }
}

GameObject* Player::update(const InputState& input, World& world, float cameraTheta) {
    GameObject* activatedSwitch = nullptr;
    m_rotationY = cameraTheta;

    Vector3 moveDelta(0,0,0), moveVecXZ(0,0,0);
    float fwdX = -std::cos(cameraTheta), fwdZ = -std::sin(cameraTheta);
    float rgtX = -fwdZ, rgtZ = fwdX;
    if (input.forward) { moveVecXZ.x += fwdX; moveVecXZ.z += fwdZ; }
    if (input.back)    { moveVecXZ.x -= fwdX; moveVecXZ.z -= fwdZ; }
    if (input.left)    { moveVecXZ.x -= rgtX; moveVecXZ.z -= rgtZ; }
    if (input.right)   { moveVecXZ.x += rgtX; moveVecXZ.z += rgtZ; }
    float speed = input.sprinting ? MOVE_SPEED * SPRINT_MULTIPLIER : MOVE_SPEED;
    if (moveVecXZ.length() > 0.0001f) {
        moveVecXZ.normalize();
        moveDelta.x = moveVecXZ.x * speed;
        moveDelta.z = moveVecXZ.z * speed;
    }
    m_velocity.y += GRAVITY;
    moveDelta.y = m_velocity.y;
    m_onGround = false;

    m_position.x += moveDelta.x;
    for (auto& object : world.getGameObjects()) {
        AABB playerAABB = {m_collider.min + m_position, m_collider.max + m_position};
        if(checkCollision(playerAABB, object.getBroadPhaseAABB())) {
            if (object.getType() == ObjectType::SWITCH && !object.isActive()) {
                object.activate();
                activatedSwitch = &object;
            }
            if(moveDelta.x > 0) m_position.x = object.getBroadPhaseAABB().min.x - m_collider.max.x;
            else if(moveDelta.x < 0) m_position.x = object.getBroadPhaseAABB().max.x - m_collider.min.x;
        }
    }
    m_position.z += moveDelta.z;
    for (auto& object : world.getGameObjects()) {
        AABB playerAABB = {m_collider.min + m_position, m_collider.max + m_position};
        if(checkCollision(playerAABB, object.getBroadPhaseAABB())) {
            if (object.getType() == ObjectType::SWITCH && !object.isActive()) {
                object.activate();
                activatedSwitch = &object;
            }
            if(moveDelta.z > 0) m_position.z = object.getBroadPhaseAABB().min.z - m_collider.max.z;
            else if(moveDelta.z < 0) m_position.z = object.getBroadPhaseAABB().max.z - m_collider.min.z;
        }
    }
    m_position.y += moveDelta.y;
    for (auto& object : world.getGameObjects()) {
        AABB playerAABB = {m_collider.min + m_position, m_collider.max + m_position};
        if(checkCollision(playerAABB, object.getBroadPhaseAABB())) {
            if (object.getType() == ObjectType::SWITCH && !object.isActive()) {
                object.activate();
                activatedSwitch = &object;
            }
            if(moveDelta.y > 0) { m_position.y = object.getBroadPhaseAABB().min.y - m_collider.max.y; m_velocity.y = 0; }
            else if(moveDelta.y < 0) { m_position.y = object.getBroadPhaseAABB().max.y - m_collider.min.y; m_velocity.y = 0; m_onGround = true; }
        }
    }
    if (m_position.y <= 0.0f) { m_position.y = 0.0f; if (m_velocity.y < 0) m_velocity.y = 0.0f; m_onGround = true; }

    return activatedSwitch;
}

void Player::render() const {
    glPushMatrix();
    glTranslatef(m_position.x, m_position.y, m_position.z);
    float angleDegrees = -m_rotationY * 180.0f / PI + 90.0f;
    glRotatef(angleDegrees, 0.0f, 1.0f, 0.0f);
    m_model.render();
    glPopMatrix();
}

bool Player::checkCollision(const AABB& a, const AABB& b) const {
    return (a.max.x > b.min.x && a.min.x < b.max.x &&
            a.max.y > b.min.y && a.min.y < b.max.y &&
            a.max.z > b.min.z && a.min.z < b.max.z);
}
