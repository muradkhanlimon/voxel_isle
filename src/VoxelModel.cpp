#include "VoxelModel.h"
#include <GL/freeglut.h>
#include <cfloat>

VoxelModel::VoxelModel() {
    m_broadPhaseCollider.min = {FLT_MAX, FLT_MAX, FLT_MAX};
    m_broadPhaseCollider.max = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
}

void VoxelModel::addVoxel(const Voxel& voxel, const AABB& collider) {
    m_voxels.push_back(voxel);
    m_narrowPhaseColliders.push_back(collider);
}

void VoxelModel::finalize() {
    if (m_narrowPhaseColliders.empty()) return;

    m_broadPhaseCollider.min = m_narrowPhaseColliders[0].min;
    m_broadPhaseCollider.max = m_narrowPhaseColliders[0].max;

    for (size_t i = 1; i < m_narrowPhaseColliders.size(); ++i) {
        const auto& box = m_narrowPhaseColliders[i];
        if (box.min.x < m_broadPhaseCollider.min.x) m_broadPhaseCollider.min.x = box.min.x;
        if (box.min.y < m_broadPhaseCollider.min.y) m_broadPhaseCollider.min.y = box.min.y;
        if (box.min.z < m_broadPhaseCollider.min.z) m_broadPhaseCollider.min.z = box.min.z;
        if (box.max.x > m_broadPhaseCollider.max.x) m_broadPhaseCollider.max.x = box.max.x;
        if (box.max.y > m_broadPhaseCollider.max.y) m_broadPhaseCollider.max.y = box.max.y;
        if (box.max.z > m_broadPhaseCollider.max.z) m_broadPhaseCollider.max.z = box.max.z;
    }
}

// MODIFIED: Signature changed and root glTranslatef removed.
void VoxelModel::render() const {
    glPushMatrix();
    // The matrix is already translated and rotated to the object's world space.
    // We only need to render the voxels relative to that space.

    for (const auto& voxel : m_voxels) {
        glPushMatrix();
        glTranslatef(voxel.relativePosition.x, voxel.relativePosition.y, voxel.relativePosition.z);
        glScalef(voxel.size.x, voxel.size.y, voxel.size.z);
        glColor3f(voxel.color.x, voxel.color.y, voxel.color.z);
        glutSolidCube(1.0);
        glPopMatrix();
    }
    glPopMatrix();
}

const std::vector<AABB>& VoxelModel::getNarrowPhaseColliders() const {
    return m_narrowPhaseColliders;
}

const AABB& VoxelModel::getBroadPhaseCollider() const {
    return m_broadPhaseCollider;
}
