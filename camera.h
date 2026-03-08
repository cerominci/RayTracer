#ifndef CAMERA_H
#define CAMERA_H

#include "vec3.h"
#include "ray.h"
#include "parser.h"
#include <iostream>

class Camera {
private:
    Vec3 position;
    Vec3 u, v, w;

    float left, right, bottom, top;
    float nearDistance;
    int imageWidth, imageHeight;

    Vec3 q; 
    float du, dv;

public:
    std::string imageName;

    Camera(const parser::Camera& cam)
        : position(cam.position)
        , left(cam.near_plane.x), right(cam.near_plane.y)
        , bottom(cam.near_plane.z), top(cam.near_plane.w)
        , nearDistance(cam.near_distance)
        , imageWidth(cam.image_width), imageHeight(cam.image_height)
        , imageName(cam.image_name)
    {
        Vec3 gaze(cam.gaze), up(cam.up);

        w = (gaze * -1.0f).normalized(); 
        u = up.cross(w).normalized();
        v = w.cross(u);

        Vec3 m = position - w * nearDistance;

        q = m + u * left + v * top;

        du = (right - left) / imageWidth;
        dv = (top - bottom) / imageHeight;
    }

    int  getWidth()  const { return imageWidth; }
    int  getHeight() const { return imageHeight; }
    Vec3 getPosition() const { return position; }

    Ray generateRay(int i, int j) const {
        float su = (i + 0.5f) * du;
        float sv = (j + 0.5f) * dv;

        Vec3 s = q + u * su - v * sv;
        return Ray(position, s - position, 0);
    }
};

#endif
