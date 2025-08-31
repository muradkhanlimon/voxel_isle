#ifndef AABB_H
#define AABB_H

#include "Vector3.h"

// Defines an Axis-Aligned Bounding Box using two Vector3 points.
struct AABB {
    Vector3 min;
    Vector3 max;
};

#endif // AABB_H
