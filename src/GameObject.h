#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "VoxelModel.h"
#include "Vector3.h"

enum class ObjectType {
    DEFAULT,
    SWITCH
};

class GameObject {
public:
    GameObject(VoxelModel* model, const Vector3& position, ObjectType type = ObjectType::DEFAULT);
    GameObject(VoxelModel* modelOff, VoxelModel* modelOn, const Vector3& position, ObjectType type = ObjectType::SWITCH);

    void render() const;
    AABB getBroadPhaseAABB() const;

    // Interaction methods
    ObjectType getType() const;
    bool isActive() const;
    void activate();
    const Vector3& getPosition() const; // NEW: Public getter for position

private:
    Vector3 m_position;

    VoxelModel* m_modelOff;
    VoxelModel* m_modelOn;

    ObjectType m_type;
    bool m_isActive;
};

#endif // GAME_OBJECT_H
