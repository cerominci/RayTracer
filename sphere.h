#ifndef SPHERE_H
#define SPHERE_H

#include "object.h"
#include "parser.h"

class Sphere : public Object {
private:
    Vec3 center;
    float radius;
    float radiusSquared;

public:
    Sphere(const parser::Sphere& sphere, const parser::Vec3f& centerVertex)
        : Object(sphere.material_id - 1)
        , center(centerVertex)
        , radius(sphere.radius)
        , radiusSquared(radius * radius)
    {}


    bool intersect(const Ray& ray, HitRecord& hit, float tMin, float tMax) const override {
        const float epsilon = 1e-6f;
        
        Vec3 oc = ray.origin - center;
        
        float a = ray.direction.dot(ray.direction);
        float halfB = ray.direction.dot(oc);
        float c = oc.dot(oc) - radiusSquared;
        
        float discriminant = halfB * halfB - a * c;
        
        if (discriminant < 0) {
            return false;
        }
        
        float sqrtD = std::sqrt(discriminant);
        
        float root = (-halfB - sqrtD) / a;
        if (root < tMin - epsilon || root > tMax + epsilon) {
            root = (-halfB + sqrtD) / a;
            if (root < tMin - epsilon || root > tMax + epsilon) {
                return false;
            }
        }
        
        Vec3 hitPoint = ray.at(root);
        Vec3 outwardNormal = (hitPoint - center) / radius;
        
        fillHitRecord(ray, root, outwardNormal, hit);
        return true;
    }
};

#endif