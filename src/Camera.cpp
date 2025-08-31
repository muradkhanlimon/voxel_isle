#include "Camera.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <cfloat>

// RESTORED: Original camera constants
const float Camera::MOVE_SENSITIVITY = 0.003f;
const float Camera::ZOOM_SENSITIVITY = 0.5f;
const float Camera::SMOOTHING = 0.1f;
const float Camera::COLLISION_PADDING = 0.3f;
const float Camera::PI = 3.14159265359f;
// NOTE: MIN/MAX constants from your original file were not present, using reasonable defaults based on your logic
const float Camera::MIN_RADIUS = 3.0f;
const float Camera::MAX_RADIUS = 25.0f;

Camera::Camera()
    : m_targetRadius(8.0f), m_targetTheta(0.785f), m_targetPhi(1.2f),
      m_currentRadius(8.0f), m_currentTheta(0.785f), m_currentPhi(1.2f),
      m_targetLookAt(0,0,0), m_currentLookAt(0,0,0)
{}

float Camera::getCurrentTheta() const {
    return m_currentTheta;
}

void Camera::update(const Vector3& playerPosition) {
    m_targetLookAt = playerPosition; // Target the player's base position

    m_currentRadius += (m_targetRadius - m_currentRadius) * SMOOTHING;
    m_currentTheta += (m_targetTheta - m_currentTheta) * SMOOTHING;
    m_currentPhi += (m_targetPhi - m_currentPhi) * SMOOTHING;
    m_currentLookAt = m_currentLookAt + (m_targetLookAt - m_currentLookAt) * SMOOTHING;
}

void Camera::applyViewMatrix(const std::vector<AABB>& worldColliders) {
    // --- RESTORED: Original spherical coordinate calculation ---
    Vector3 idealEye;
    idealEye.x = m_currentLookAt.x + m_currentRadius * std::sin(m_currentPhi) * std::cos(m_currentTheta);
    idealEye.y = m_currentLookAt.y + m_currentRadius * std::cos(m_currentPhi);
    idealEye.z = m_currentLookAt.z + m_currentRadius * std::sin(m_currentPhi) * std::sin(m_currentTheta);

    // --- RESTORED: Original collision logic ---
    Vector3 camRayDir = idealEye - m_currentLookAt;
    float closestT = 1.0f;

    for (const auto& box : worldColliders) {
        float t = 1.0f; // Note: original code passed a non-const ref, assuming this was the intent
        if (rayAABBIntersection(m_currentLookAt, camRayDir, box, t)) {
            if (t < closestT) {
                closestT = t;
            }
        }
    }

    float zoomFactor = closestT - (COLLISION_PADDING / m_currentRadius);
    Vector3 finalEye = m_currentLookAt + camRayDir * zoomFactor;

    gluLookAt(finalEye.x, finalEye.y, finalEye.z,
              m_currentLookAt.x, m_currentLookAt.y, m_currentLookAt.z,
              0.0, 1.0, 0.0);
}

void Camera::onMouseMove(int dx, int dy) {
    // --- RESTORED: Original mouse handling logic ---
    m_targetTheta += dx * MOVE_SENSITIVITY;
    m_targetPhi += dy * MOVE_SENSITIVITY;

    if (m_targetPhi < 0.1f) m_targetPhi = 0.1f;
    if (m_targetPhi > (PI / 2.0f) - 0.01f) m_targetPhi = (PI / 2.0f) - 0.01f;
}

void Camera::onMouseWheel(int direction) {
    // --- RESTORED: Original zoom logic ---
    m_targetRadius -= direction * ZOOM_SENSITIVITY;
    if (m_targetRadius < MIN_RADIUS) m_targetRadius = MIN_RADIUS;
    if (m_targetRadius > MAX_RADIUS) m_targetRadius = MAX_RADIUS;
}

bool Camera::rayAABBIntersection(const Vector3& rayStart, const Vector3& rayDir, const AABB& box, float& t) const {
    // --- RESTORED: Original ray intersection implementation ---
    float tmin = -FLT_MAX, tmax = FLT_MAX;
    float start[3] = {rayStart.x, rayStart.y, rayStart.z};
    float dir[3] = {rayDir.x, rayDir.y, rayDir.z};
    float boxMin[3] = {box.min.x, box.min.y, box.min.z};
    float boxMax[3] = {box.max.x, box.max.y, box.max.z};

    for (int i = 0; i < 3; ++i) {
        if (std::abs(dir[i]) < 1e-6) {
            if (start[i] < boxMin[i] || start[i] > boxMax[i]) return false;
        } else {
            float ood = 1.0f / dir[i];
            float t1 = (boxMin[i] - start[i]) * ood;
            float t2 = (boxMax[i] - start[i]) * ood;
            if (t1 > t2) std::swap(t1, t2);
            tmin = std::max(tmin, t1);
            tmax = std::min(tmax, t2);
            if (tmin > tmax) return false;
        }
    }
    t = tmin;
    return t < 1.0f && t > 0.0f;
}
