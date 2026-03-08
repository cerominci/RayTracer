#ifndef OBJECT_H
#define OBJECT_H

#include "ray.h"
#include "hitrecord.h"

namespace parser { struct Material; }

class Object {
protected:
    int materialId;                     
    const parser::Material* material;

public:
    explicit Object(int matId) : materialId(matId), material(nullptr) {}
    virtual ~Object() = default;

    virtual bool intersect(const Ray& ray, HitRecord& hit,
                           float tMin, float tMax) const = 0;

    inline void setMaterial(const parser::Material* mat) { material = mat; }

    inline int getMaterialId() const { return materialId; }
    inline const parser::Material* getMaterial() const { return material; }

protected:
    inline void fillHitRecord(const Ray& ray, float t, const Vec3& outwardNormal,
                              HitRecord& hit) const
    {
        hit.t = t;
        hit.position = ray.at(t);
        hit.setFaceNormal(ray, outwardNormal);
        hit.material = material; 
    }
};

#endif
