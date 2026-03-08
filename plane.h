#ifndef PLANE_H
#define PLANE_H

#include "object.h"
#include "parser.h"

class Plane : public Object {
private:
    Vec3 point;
    Vec3 normal;

public:
    Plane(const parser::Plane& plane,
          const std::vector<parser::Vec3f>& vertices)
        : Object(plane.material_id - 1)
        , point(vertices[plane.center_vertex_id - 1])
        , normal(Vec3(plane.normal).normalized()) 
    {}

    bool intersect(const Ray& ray, HitRecord& hit, float tMin, float tMax) const override {
        const float epsilon = 1e-6f;
    
        float denom = ray.direction.dot(normal);
 
        if (std::abs(denom) < epsilon) {
            return false;
        }
        
        float t = (point - ray.origin).dot(normal) / denom;
        
        if (t < tMin - epsilon || t > tMax + epsilon) {
            return false;
        }
        
        fillHitRecord(ray, t, normal, hit);
        return true;
    }
};

#endif