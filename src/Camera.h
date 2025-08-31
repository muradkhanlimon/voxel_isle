#ifndef CAMERA_H
#define CAMERA_H

#include "Vector3.h"
#include <vector>
#include "AABB.h"
#include "IInputListener.h" // Include the interface

class Camera : public IInputListener {
public:
    Camera();

    void update(const Vector3& playerPosition);
    void applyViewMatrix(const std::vector<AABB>& worldColliders);

    // Overrides of the interface methods
    void onMouseMove(int dx, int dy) override;
    void onMouseWheel(int direction) override;

    float getCurrentTheta() const;

private:
    bool rayAABBIntersection(const Vector3& rayStart, const Vector3& rayDir, const AABB& box, float& t) const;

    float m_targetRadius;
    float m_targetTheta;
    float m_targetPhi;

    float m_currentRadius;
    float m_currentTheta;
    float m_currentPhi;

    Vector3 m_targetLookAt;
    Vector3 m_currentLookAt;

    // Constants
    static const float MOVE_SENSITIVITY;
    static const float ZOOM_SENSITIVITY;
    static const float SMOOTHING;
    static const float COLLISION_PADDING;
    static const float MIN_RADIUS;
    static const float MAX_RADIUS;
    static const float MIN_PHI;
    static const float MAX_PHI;
    static const float PI;
};

#endif // CAMERA_H
