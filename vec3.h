#ifndef VEC3_H
#define VEC3_H

#include <cmath>
#include <cassert>
#include "parser.h"

class Vec3 {
public:
    float x, y, z;
    static constexpr float EPS = 1e-8f;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    Vec3(const parser::Vec3f& v) : x(v.x), y(v.y), z(v.z) {}
    Vec3(const parser::Vec3i& v) 
        : x(static_cast<float>(v.x)), 
          y(static_cast<float>(v.y)), 
          z(static_cast<float>(v.z)) {}

    Vec3 operator+(const Vec3& v) const { return Vec3(x + v.x, y + v.y, z + v.z); }
    Vec3 operator-(const Vec3& v) const { return Vec3(x - v.x, y - v.y, z - v.z); }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }

    Vec3 operator*(float t) const { return Vec3(x * t, y * t, z * t); }
    Vec3 operator/(float t) const {
        assert(std::fabs(t) > EPS);
        float inv = 1.0f / t;
        return Vec3(x * inv, y * inv, z * inv);
    }

    Vec3 operator*(const Vec3& v) const { return Vec3(x * v.x, y * v.y, z * v.z); }

    Vec3& operator+=(const Vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    Vec3& operator*=(float t) { x *= t; y *= t; z *= t; return *this; }

    float dot(const Vec3& v) const { return x * v.x + y * v.y + z * v.z; }

    Vec3 cross(const Vec3& v) const {
        return Vec3(
            y * v.z - z * v.y,
            z * v.x - x * v.z,
            x * v.y - y * v.x
        );
    }

    float lengthSquared() const { return x * x + y * y + z * z; }
    float length() const { return std::sqrt(lengthSquared()); }

    Vec3 normalized() const {
        float len = length();
        return (len > EPS) ? (*this / len) : Vec3();
    }

    void normalize() {
        float len = length();
        if (len > EPS) {
            x /= len;
            y /= len;
            z /= len;
        } else {
            x = y = z = 0.0f;
        }
    }

    static float determinant(const Vec3& a, const Vec3& b, const Vec3& c) {
        return a.x * (b.y * c.z - b.z * c.y)
             + a.y * (b.z * c.x - b.x * c.z)
             + a.z * (b.x * c.y - b.y * c.x);
    }

    static float triple(const Vec3& a, const Vec3& b, const Vec3& c) {
        return a.dot(b.cross(c));
    }
};

inline Vec3 operator*(float t, const Vec3& v) { return v * t; }
inline float dot(const Vec3& a, const Vec3& b) { return a.dot(b); }
inline Vec3 cross(const Vec3& a, const Vec3& b) { return a.cross(b); }

inline parser::Vec3f toParser(const Vec3& v) { return {v.x, v.y, v.z}; }
inline Vec3 toVec3(const parser::Vec3f& v) { return Vec3(v.x, v.y, v.z); }

#endif
