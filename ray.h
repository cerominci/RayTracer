#ifndef RAY_H
#define RAY_H

#include "vec3.h"

class Ray {
public:
    Vec3 origin;
    Vec3 direction; 
    int  depth;  

    Ray() : origin(), direction(0.0f, 0.0f, 0.0f), depth(0) {}

    Ray(const Vec3& o, const Vec3& d, int dep = 0)
        : origin(o), direction(d.normalized()), depth(dep) {}

    Vec3 at(float t) const { return origin + direction * t; } // r(t) = o + t d

    static Ray fromTo(const Vec3& from, const Vec3& to, int dep = 0) {
        Vec3 dir = to - from;
        if (dir.lengthSquared() <= Vec3::EPS * Vec3::EPS)
            return Ray(from, Vec3(0.0f, 0.0f, 0.0f), dep);
        return Ray(from, dir, dep);
    }

    static Ray spawn(const Vec3& P, const Vec3& N, const Vec3& dir,
                     float epsilon, int dep = 0)
    {
        Vec3 ndir = dir.normalized();
        float s = (dot(ndir, N) >= 0.0f) ? 1.0f : -1.0f;
        return Ray(P + N * (epsilon * s), ndir, dep);
    }


    static Ray shadow(const Vec3& P, const Vec3& N, const Vec3& target,
                      float epsilon, int dep = 0)
    {
        Vec3 dir = target - P;
        if (dir.lengthSquared() <= Vec3::EPS * Vec3::EPS)
            return Ray(P, Vec3(0.0f, 0.0f, 0.0f), dep);
        float s = (dot(dir, N) >= 0.0f) ? 1.0f : -1.0f;
        return Ray(P + N * (epsilon * s), dir, dep);
    }
};

#endif
