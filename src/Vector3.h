#ifndef VECTOR3_H
#define VECTOR3_H

#include <cmath>

// A simple 3D Vector struct with basic operations.
struct Vector3 {
    float x = 0.0f, y = 0.0f, z = 0.0f;

    // Constructors
    Vector3() = default;
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

    // Vector operations
    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 operator*(float scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    float length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    void normalize() {
        float l = length();
        if (l > 0) {
            x /= l;
            y /= l;
            z /= l;
        }
    }
};

#endif // VECTOR3_H
