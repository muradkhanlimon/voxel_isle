#ifndef VOXEL_H
#define VOXEL_H

#include "Vector3.h"

// Represents a single cuboid building block for our models.
struct Voxel {
    Vector3 relativePosition;
    Vector3 size;
    Vector3 color;

    Voxel(const Vector3& pos, const Vector3& sz, const Vector3& col)
        : relativePosition(pos), size(sz), color(col) {}
};

#endif // VOXEL_H
