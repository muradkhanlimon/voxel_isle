#include "GameObject.h"
#include <GL/freeglut.h>

GameObject::GameObject(VoxelModel* model, const Vector3& position, ObjectType type)
    : m_position(position), m_modelOff(model), m_modelOn(nullptr), m_type(type), m_isActive(false)
{}

GameObject::GameObject(VoxelModel* modelOff, VoxelModel* modelOn, const Vector3& position, ObjectType type)
    : m_position(position), m_modelOff(modelOff), m_modelOn(modelOn), m_type(type), m_isActive(false)
{}

void GameObject::render() const {
    const VoxelModel* modelToRender = (m_isActive && m_modelOn) ? m_modelOn : m_modelOff;
    if (!modelToRender) return;

    glPushMatrix();
    glTranslatef(m_position.x, m_position.y, m_position.z);
    modelToRender->render();
    glPopMatrix();
}

AABB GameObject::getBroadPhaseAABB() const {
    const VoxelModel* currentModel = (m_isActive && m_modelOn) ? m_modelOn : m_modelOff;
    if (!currentModel) {
        return AABB();
    }

    AABB worldAABB = currentModel->getBroadPhaseCollider();
    worldAABB.min = worldAABB.min + m_position;
    worldAABB.max = worldAABB.max + m_position;

    return worldAABB;
}

ObjectType GameObject::getType() const {
    return m_type;
}

bool GameObject::isActive() const {
    return m_isActive;
}

void GameObject::activate() {
    m_isActive = true;
}

// NEW: Implementation for the getter
const Vector3& GameObject::getPosition() const {
    return m_position;
}
