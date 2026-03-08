#ifndef CYLINDER_H
#define CYLINDER_H

#include "object.h"
#include "parser.h"
#include <limits>

class Cylinder : public Object {
private:
    Vec3 center;
    Vec3 axis; 
    float radius;
    float radiusSquared; 
    float halfHeight;   
    float heightMin, heightMax;

public:
    Cylinder(const parser::Cylinder& cyl, 
             const std::vector<parser::Vec3f>& vertices)
        : Object(cyl.material_id - 1)
        , center(vertices[cyl.center_vertex_id - 1])
        , axis(Vec3(cyl.axis).normalized())
        , radius(cyl.radius)
        , radiusSquared(radius * radius)
        , halfHeight(cyl.height * 0.5f)
        , heightMin(-halfHeight)
        , heightMax(halfHeight)
    {}

    bool intersect(const Ray& ray, HitRecord& hit, float tMin, float tMax) const override {
        const float epsilon = 1e-6f;
        float closestT = std::numeric_limits<float>::infinity();
        Vec3 closestNormal;
        bool foundHit = false;
        
        if (!intersectSide(ray, tMin, tMax, closestT, closestNormal, epsilon)) {
            // Even if no side hit, check caps
        }
        
        if (closestT < std::numeric_limits<float>::infinity()) {
            foundHit = true;
        }
        
        float capT;
        Vec3 capNormal;
        
        if (intersectCap(ray, center + axis * heightMin, axis * -1.0f, 
                        tMin, tMax, capT, epsilon)) {
            if (capT < closestT) {
                closestT = capT;
                closestNormal = axis * -1.0f;
                foundHit = true;
            }
        }
        
        if (intersectCap(ray, center + axis * heightMax, axis, 
                        tMin, tMax, capT, epsilon)) {
            if (capT < closestT) {
                closestT = capT;
                closestNormal = axis;
                foundHit = true;
            }
        }
        
        if (foundHit && closestT >= tMin && closestT <= tMax) {
            fillHitRecord(ray, closestT, closestNormal, hit);
            return true;
        }
        
        return false;
    }

private:
    bool intersectSide(const Ray& ray, float tMin, float tMax,
                      float& outT, Vec3& outNormal, float epsilon) const {
  
        Vec3 oc = ray.origin - center;
        
        Vec3 d_perp = ray.direction - axis * ray.direction.dot(axis);
        Vec3 oc_perp = oc - axis * oc.dot(axis);
        
        float a = d_perp.dot(d_perp);
        
        if (a < epsilon) {
            return false;
        }
        
        float halfB = d_perp.dot(oc_perp);
        float c = oc_perp.dot(oc_perp) - radiusSquared;
        
        float discriminant = halfB * halfB - a * c;
        
        if (discriminant < 0) {
            return false; 
        }
        
        float sqrtD = std::sqrt(discriminant);
        float invA = 1.0f / a;
        
        float t1 = (-halfB - sqrtD) * invA;
        float t2 = (-halfB + sqrtD) * invA;
        
        if (t1 >= tMin && t1 <= tMax) {
            Vec3 p = ray.at(t1);
            float h = (p - center).dot(axis);
            
            if (h >= heightMin - epsilon && h <= heightMax + epsilon) {
                outT = t1;
                Vec3 pc = p - center;
                Vec3 projOnAxis = axis * pc.dot(axis);
                outNormal = (pc - projOnAxis).normalized();
                return true;
            }
        }
        
        if (t2 >= tMin && t2 <= tMax) {
            Vec3 p = ray.at(t2);
            float h = (p - center).dot(axis);
            
            if (h >= heightMin - epsilon && h <= heightMax + epsilon) {
                outT = t2;
                Vec3 pc = p - center;
                Vec3 projOnAxis = axis * pc.dot(axis);
                outNormal = (pc - projOnAxis).normalized();
                return true;
            }
        }
        
        return false;
    }
    
    bool intersectCap(const Ray& ray, const Vec3& capCenter, 
                     const Vec3& capNormal, float tMin, float tMax,
                     float& outT, float epsilon) const {
        float denom = ray.direction.dot(capNormal);
        
        if (std::abs(denom) < epsilon) {
            return false;
        }
        
        float t = (capCenter - ray.origin).dot(capNormal) / denom;
        
        if (t < tMin || t > tMax) {
            return false;
        }
        
        Vec3 p = ray.at(t);
        Vec3 toHit = p - capCenter;
        float distSquared = toHit.dot(toHit);
        
        if (distSquared <= radiusSquared + epsilon) {
            outT = t;
            return true;
        }
        
        return false;
    }
};

#endif