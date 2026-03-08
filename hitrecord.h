#ifndef HITRECORD_H
#define HITRECORD_H

#include "vec3.h"
#include "ray.h"
#include <limits>                           

namespace parser {
    struct Material;
}

struct HitRecord {
    float t;                          
    Vec3 position;  
    Vec3 normal;
    const parser::Material* material;
    bool frontFace;              
    
    HitRecord() 
        : t(std::numeric_limits<float>::infinity())
        , position()
        , normal()
        , material(nullptr)
        , frontFace(true) 
    {}


    void setFaceNormal(const Ray& ray, const Vec3& outwardNormal) {
        Vec3 n = outwardNormal.normalized();
        frontFace = ray.direction.dot(n) < 0.0f;  
        normal    = frontFace ? n : (n * -1.0f);
    }


    bool isValid() const {
        return material != nullptr && t < std::numeric_limits<float>::infinity();
    }


    void reset() {
        t = std::numeric_limits<float>::infinity();
        position = Vec3();
        normal = Vec3();
        material = nullptr;
        frontFace = true;
    }


    void finalize(const Ray& ray, float tHit, const Vec3& outwardNormal, const parser::Material* mat) {
        t = tHit;
        position = ray.at(tHit);
        material = mat;
        setFaceNormal(ray, outwardNormal);
}

};

#endif