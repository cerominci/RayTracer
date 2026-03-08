#ifndef SCENE_H
#define SCENE_H

#include "parser.h"
#include "camera.h"
#include "object.h"
#include "sphere.h"
#include "triangle.h"
#include "plane.h"
#include "cylinder.h"
#include "vec3.h"
#include <vector>
#include <memory>
#include <limits>

class Scene {
private:
    parser::Scene parserScene;

    std::vector<Camera> cameras;

    std::vector<std::unique_ptr<Object>> objects;

    Vec3 backgroundColor;
    Vec3 ambientLight;
    float shadowRayEpsilon;
    int maxRecursionDepth;

public:
    Scene(const std::string& filename) {
        parserScene.loadFromXml(filename);
      
        backgroundColor = Vec3(parserScene.background_color.x, parserScene.background_color.y, parserScene.background_color.z);
        ambientLight = Vec3(parserScene.ambient_light.x, parserScene.ambient_light.y, parserScene.ambient_light.z);
        shadowRayEpsilon = parserScene.shadow_ray_epsilon;
        maxRecursionDepth = parserScene.max_recursion_depth;
        
        for (const auto& cam : parserScene.cameras) {
            cameras.emplace_back(cam);
        }
    
        buildObjects();
        linkMaterials();
    }
    
    const std::vector<Camera>& getCameras() const { return cameras; }
    const Vec3& getBackgroundColor() const { return backgroundColor; }
    const Vec3& getAmbientLight() const { return ambientLight; }
    float getShadowRayEpsilon() const { return shadowRayEpsilon; }
    int getMaxRecursionDepth() const { return maxRecursionDepth; }
    
    const std::vector<parser::PointLight>& getPointLights() const {
        return parserScene.point_lights;
    }

    bool intersect(const Ray& ray, HitRecord& hit, float tMin = 0.0f, float tMax = std::numeric_limits<float>::infinity()) const {
        HitRecord tempHit;
        bool hitAnything = false;
        float closestSoFar = tMax;
        
        for (const auto& object : objects) {
            if (object->intersect(ray, tempHit, tMin, closestSoFar)) {
                hitAnything = true;
                closestSoFar = tempHit.t;
                hit = tempHit;
            }
        }
        
        return hitAnything;
    }

    bool isInShadow(const Vec3& P, const Vec3& N, const Vec3& lightPos) const {
        Vec3 toL = lightPos - P;
        float dist = toL.length();
        if (dist <= shadowRayEpsilon) return false;
        Ray shadowRay = Ray::shadow(P, N, lightPos, shadowRayEpsilon);
        HitRecord tmp;
        return intersect(shadowRay, tmp, 0.0f, dist - shadowRayEpsilon);
    }


private:
    void buildObjects() {
        for (const auto& sphere : parserScene.spheres) {
            const auto& centerVertex = parserScene.vertex_data[sphere.center_vertex_id - 1];
            objects.push_back(std::unique_ptr<Object>(new Sphere(sphere, centerVertex)));
        }
        
        for (const auto& triangle : parserScene.triangles) {
            objects.push_back(std::unique_ptr<Object>(new Triangle(triangle, parserScene.vertex_data)));
        }
        
        for (const auto& mesh : parserScene.meshes) {
            for (const auto& face : mesh.faces) {
                objects.push_back(std::unique_ptr<Object>(new Triangle(
                    face, mesh.material_id - 1, parserScene.vertex_data)));
            }
        }
        
        for (const auto& plane : parserScene.planes) {
            objects.push_back(std::unique_ptr<Object>(new Plane(plane, parserScene.vertex_data)));
        }
        
        for (const auto& cylinder : parserScene.cylinders) {
            objects.push_back(std::unique_ptr<Object>(new Cylinder(cylinder, parserScene.vertex_data)));
        }
    }
    
    void linkMaterials() {
        for (auto& object : objects) {
            int matId = object->getMaterialId();
            if (matId >= 0 && matId < parserScene.materials.size()) {
                object->setMaterial(&parserScene.materials[matId]);
            }
        }
    }
};

#endif