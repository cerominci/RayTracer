#ifndef SHADING_H
#define SHADING_H

#include "vec3.h"
#include "ray.h"
#include "hitrecord.h"
#include "parser.h"
#include <algorithm>
#include <cmath>

class Scene; 

class Shader {
public:
    static Vec3 traceRay(const Ray& ray, const Scene& scene, int depth = 0);
    
    static Vec3 computeShading(const Ray& ray, const HitRecord& hit,
                              const Vec3& ambientLight,
                              const std::vector<parser::PointLight>& pointLights,
                              const Scene& scene);
    
    static void toRGB(const Vec3& color, unsigned char* rgb) {
        rgb[0] = static_cast<unsigned char>(std::round(color.x));
        rgb[1] = static_cast<unsigned char>(std::round(color.y));
        rgb[2] = static_cast<unsigned char>(std::round(color.z));
    }

private:
    // k_a * I_a
    static Vec3 computeAmbient(const parser::Material& material,
                              const Vec3& ambientLight) {
        return Vec3(material.ambient) * ambientLight;
    }
    
    // k_d * max(0, n·w_i) * (I / r²)
    static Vec3 computeDiffuse(const parser::Material& material,
                              const Vec3& normal,
                              const Vec3& lightDir,
                              const Vec3& lightIntensity,
                              float distanceSquared) {
        float nDotL = std::max(0.0f, normal.dot(lightDir));
        Vec3 irradiance = lightIntensity / distanceSquared;
        return Vec3(material.diffuse) * irradiance * nDotL;
    }
    
    // k_s * max(0, n·h)^p * (I / r²)
    static Vec3 computeSpecular(const parser::Material& material,
                               const Vec3& normal,
                               const Vec3& lightDir,
                               const Vec3& viewDir,
                               const Vec3& lightIntensity,
                               float distanceSquared) {
        Vec3 halfVector = (lightDir + viewDir).normalized();
        float nDotH = std::max(0.0f, normal.dot(halfVector));
        
        float nDotL = normal.dot(lightDir);
        if (nDotL <= 0.0f) {
            return Vec3(0, 0, 0);
        }
        
        float specularFactor = std::pow(nDotH, material.phong_exponent);
        Vec3 irradiance = lightIntensity / distanceSquared;
        
        return Vec3(material.specular) * irradiance * specularFactor;
    }
    
    static void clampColor(Vec3& color) {
        color.x = std::max(0.0f, std::min(255.0f, color.x));
        color.y = std::max(0.0f, std::min(255.0f, color.y));
        color.z = std::max(0.0f, std::min(255.0f, color.z));
    }
    
    // r = -d + 2n(n·d)
    static Vec3 reflect(const Vec3& incident, const Vec3& normal) {
        return incident - normal * (2.0f * incident.dot(normal));
    }
};

#endif