#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "object.h"
#include "parser.h"

class Triangle : public Object {
private:
    Vec3 v0, v1, v2;
    Vec3 normal; 
    Vec3 edge1, edge2; 

public:
    Triangle(const parser::Face& face, int matId,
             const std::vector<parser::Vec3f>& vertices)
        : Object(matId)
        , v0(vertices[face.v0_id - 1])
        , v1(vertices[face.v1_id - 1])
        , v2(vertices[face.v2_id - 1])
    {
        edge1 = v1 - v0;
        edge2 = v2 - v0;
        
        normal = edge1.cross(edge2).normalized();
    }

    Triangle(const parser::Triangle& tri,
             const std::vector<parser::Vec3f>& vertices)
        : Object(tri.material_id - 1) 
        , v0(vertices[tri.indices.v0_id - 1])
        , v1(vertices[tri.indices.v1_id - 1])
        , v2(vertices[tri.indices.v2_id - 1])
    {
        edge1 = v1 - v0;
        edge2 = v2 - v0;
        normal = edge1.cross(edge2).normalized();
    }

bool intersect(const Ray& ray, HitRecord& hit, float tMin, float tMax) const override {
    const float eps = 1e-8f;

    Vec3 pvec = cross(ray.direction, edge2);
    float det = dot(edge1, pvec);
    if (std::fabs(det) < eps) return false;
    float invDet = 1.0f / det;

    Vec3 tvec = ray.origin - v0;
    float u = dot(tvec, pvec) * invDet;
    if (u < -eps || u > 1.0f + eps) return false;

    Vec3 qvec = cross(tvec, edge1);
    float v = dot(ray.direction, qvec) * invDet;
    if (v < -eps || u + v > 1.0f + eps) return false;

    float t = dot(edge2, qvec) * invDet;
    if (t < tMin || t > tMax) return false;

    fillHitRecord(ray, t, normal, hit);
    return true;
}


    bool intersectWithCulling(const Ray& ray, HitRecord& hit, 
                              float tMin, float tMax) const {
        if (ray.direction.dot(normal) > 0) {
            return false;
        }
        return intersect(ray, hit, tMin, tMax);
    }
};

#endif