#ifndef BOX_H
#define BOX_H

#include "Hittable.h"
#include "Triangle.h"
#include "Rectangle.h"
#include "../BVH.h"
#include "../AABB.h"

class Box : public Shape {
    public:
    Box(const point3& minCorner, const point3& maxCorner, color col, std::shared_ptr<Shader> shade) : 
    bbox(minCorner, maxCorner),  minCorner_(minCorner), maxCorner_(maxCorner) {
            double x0 = minCorner.x();
            double y0 = minCorner.y();
            double z0 = minCorner.z();

            double x1 = maxCorner.x();
            double y1 = maxCorner.y();
            double z1 = maxCorner.z();

            faces.emplace_back(point3(x0,y0,z1), point3(x1,y0,z1), point3(x0,y1,z1),point3(x1,y1,z1),col,shade);
            faces.emplace_back(point3(x1,y0,z0), point3(x0,y0,z0), point3(x1,y1,z0),point3(x0,y1,z0),col,shade);
            faces.emplace_back(point3(x0,y0,z0), point3(x0,y0,z1), point3(x0,y1,z0),point3(x0,y1,z1),col,shade);
            faces.emplace_back(point3(x1,y0,z1), point3(x1,y0,z0), point3(x1,y1,z1),point3(x1,y1,z0),col,shade);
            faces.emplace_back(point3(x0,y1,z1), point3(x1,y1,z1), point3(x0,y1,z0),point3(x1,y1,z0),col,shade);
            faces.emplace_back(point3(x0,y0,z0), point3(x1,y0,z0), point3(x0,y0,z1),point3(x1,y0,z1),col,shade);
    }

    AABB bounding_box() const override {
    return bbox;
    }

    bool hit(double t_min, double t_max, const ray& r, HitRecord& rec) const override {
        bool hitAnything = false;
        double closest = t_max;

        for (const auto& face :faces){
            if (face.hit(t_min,closest,r,rec)){
                hitAnything = true;
                closest = rec.t;
            }
        }
        return hitAnything;
    }

    //CODE mainly for OpenGL
    std::vector<float> getOpenGLVertices(int subdivisions = 3) const override{
        std::vector<float> buffer;

        for (const Rectangle& currentFace: faces){
            auto vertices = currentFace.getOpenGLVertices();
            buffer.insert(
                buffer.end(),
                vertices.begin(),
                vertices.end());
        }
        return buffer;
    }


    //this is to have a textured box
    std::vector<float> getTexturedOpenGLVertices(
    int tileWidth = 200, int tileHeight = 200) const
    {
    const auto source = getOpenGLVertices();
    constexpr std::size_t sourceStride = 6;
    constexpr std::size_t texturedStride = 8;

    std::vector<float> vertices;
    vertices.reserve(source.size() / sourceStride * texturedStride);

    const auto span = maxCorner_ - minCorner_;
    const float atlasWidth = 3.0f * tileWidth;
    const float atlasHeight = 4.0f * tileHeight;

    for (std::size_t i = 0; i < source.size(); i += sourceStride) {
        const float x = source[i];
        const float y = source[i + 1];
        const float z = source[i + 2];
        const float nx = source[i + 3];
        const float ny = source[i + 4];
        const float nz = source[i + 5];

        // Map world coordinates to [0, 1] within this box.
        const float across = (x - minCorner_.x()) / span.x();
        const float height = (y - minCorner_.y()) / span.y();
        const float depth = (z - minCorner_.z()) / span.z();

        // Start with the front tile. Atlas rows count from the top.
        int column = 1;
        int row = 1;
        float faceU = across;
        float faceV = height;

        if (nx > 0.5f) {          // Right
            column = 2;
            faceU = 1.0f - depth;
        } else if (nx < -0.5f) {  // Left
            column = 0;
            faceU = depth;
        } else if (ny > 0.5f) {   // Top
            row = 0;
            faceV = 1.0f - depth;
        } else if (ny < -0.5f) {  // Bottom
            row = 2;
            faceV = depth;
        } else if (nz < -0.5f) {  // Back tile is upside down
            row = 3;
            faceV = 1.0f - height;
            }

            const float u =
                (column * tileWidth + 0.5f + faceU * (tileWidth - 1)) / atlasWidth;
            const float v = 1.0f -
                (row * tileHeight + 0.5f + (1.0f - faceV) * (tileHeight - 1)) / atlasHeight;

            vertices.insert(vertices.end(), {x, y, z, nx, ny, nz, u, v});
        }

        return vertices;
    }


    private:
        std::vector<Rectangle> faces;
        AABB bbox;
        point3 minCorner_;
        point3 maxCorner_;

};

#endif