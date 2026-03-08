#include "shading.h"
#include "scene.h"
#include <algorithm>
#include <cmath>


Vec3 Shader::computeShading(const Ray& ray, const HitRecord& hit,
                           const Vec3& ambientLight,
                           const std::vector<parser::PointLight>& pointLights,
                           const Scene& scene) {
    const parser::Material* material = hit.material;
    if (!material) {
        return Vec3(0, 0, 0);
    }
    
    Vec3 color = computeAmbient(*material, ambientLight);
    Vec3 viewDir = (ray.direction * -1.0f);
    
    for (const auto& light : pointLights) {
        Vec3 lightPos(light.position);
        Vec3 lightIntensity(light.intensity);
        
        if (scene.isInShadow(hit.position, hit.normal, lightPos)) {
            continue;
        }
        
        Vec3 toLight = lightPos - hit.position;
        float distanceSquared = toLight.lengthSquared();
        float distance = std::sqrt(distanceSquared);
        Vec3 lightDir = toLight / distance;
        
        color += computeDiffuse(*material, hit.normal, lightDir, 
                               lightIntensity, distanceSquared);
        
        color += computeSpecular(*material, hit.normal, lightDir, viewDir,
                                lightIntensity, distanceSquared);
    }
 
    return color;
}

Vec3 Shader::traceRay(const Ray& ray, const Scene& scene, int depth) {
    if (depth > scene.getMaxRecursionDepth()) {
        return Vec3(0, 0, 0);
    }
    
    HitRecord hit;
    
    const float epsilon = scene.getShadowRayEpsilon();
  
    float tMin = (depth > 0) ? epsilon : 0.0f;
    
    if (!scene.intersect(ray, hit, tMin)) {
        if (depth == 0) {
            return scene.getBackgroundColor();
        }
        return Vec3(0, 0, 0);
    }
    
    Vec3 color = computeShading(ray, hit, scene.getAmbientLight(),
                                scene.getPointLights(), scene);
    
    const parser::Material* material = hit.material;
    if (material && material->is_mirror) {
        Vec3 reflDir = reflect(ray.direction, hit.normal).normalized();
        Ray  reflRay = Ray::spawn(hit.position, hit.normal,
                                reflDir, epsilon, 
                                depth + 1);
        
        Vec3 reflColor = traceRay(reflRay, scene, depth + 1);
        color += Vec3(material->mirror) * reflColor;
    }
    
    clampColor(color);
    
    return color;
}