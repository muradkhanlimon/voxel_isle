#ifndef VOXEL_MODEL_H
#define VOXEL_MODEL_H

#include <vector>
#include "Voxel.h"
#include "AABB.h"

class VoxelModel {
public:
    VoxelModel();

    void addVoxel(const Voxel& voxel, const AABB& collider);
    void render() const; // MODIFIED: No longer takes a position
    void finalize();

    const std::vector<AABB>& getNarrowPhaseColliders() const;
    const AABB& getBroadPhaseCollider() const;

private:
    std::vector<Voxel> m_voxels;
    std::vector<AABB> m_narrowPhaseColliders;
    AABB m_broadPhaseCollider;
};

#endif // VOXEL_MODEL_H
