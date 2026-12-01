#include "renderlib.h"
#include <chrono>


int main(int argc, char* argv[])
{
    constexpr int width = 1000;
    constexpr int height = 1000;
    constexpr int samplesPerAxis = 4;
    constexpr int maxDepth = 5;

    Framebuffer fb(height, width);

    // A 0.5-wide image plane at focal length 0.5 matches the OpenGL FOV.
    Perspective camera(
        point3(3.0, 2.5, 6.0),
        vec3(-3.0, -1.7, -7.0),
        0.5, 0.5,
        width, height,
        0.5
    );

    Scene scene;
    scene.addLight(std::make_shared<Light>(
        point3(5.0, 8.0, 6.0), color(1.0, 1.0, 1.0)
    ));
    scene.addLight(std::make_shared<Light>(
        point3(-6.0, 5.0, 2.0), color(0.4, 0.4, 0.4)
    ));

    auto lambertian = std::make_shared<Lambertian>();
    auto blinnPhong = std::make_shared<BlinnPhong>(camera, 32);

    // Red Blinn–Phong sphere and yellow Lambertian sphere.
    scene.addObject(std::make_shared<Sphere>(
        point3(0.0, 1.0, -1.0), 1.0,
        color(0.85, 0.15, 0.15), blinnPhong
    ));
    scene.addObject(std::make_shared<Sphere>(
        point3(1.2, 0.4, 1.0), 0.4,
        color(0.95, 0.85, 0.20), lambertian
    ));

    // Two triangles form the gray floor.
    const color floorColor(0.6, 0.6, 0.6);
    scene.addObject(std::make_shared<Triangle>(
        point3(-4.0, 0.0, 3.0), point3(4.0, 0.0, 3.0),
        point3(4.0, 0.0, -5.0), floorColor, lambertian
    ));
    scene.addObject(std::make_shared<Triangle>(
        point3(-4.0, 0.0, 3.0), point3(4.0, 0.0, -5.0),
        point3(-4.0, 0.0, -5.0), floorColor, lambertian
    ));

    // Blue triangle through the red sphere and green standing triangle.
    scene.addObject(std::make_shared<Triangle>(
        point3(-2.6, 0.0, -1.0), point3(-0.2, 0.0, -1.0),
        point3(-1.4, 2.5, -1.0), color(0.2, 0.35, 0.9), lambertian
    ));
    scene.addObject(std::make_shared<Triangle>(
        point3(1.4, 0.0, 0.5), point3(2.8, 0.0, -0.5),
        point3(2.4, 1.8, 0.0), color(0.25, 0.8, 0.3), lambertian
    ));

    scene.buildBVH();

    // generateRay() already starts at the pixel center.
    // Offsets in [-0.5, 0.5] distribute the samples around that center.
    constexpr double sampleWeight = 1.0 / (samplesPerAxis * samplesPerAxis);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            color pixel(0.0, 0.0, 0.0);

            for (int sy = 0; sy < samplesPerAxis; ++sy) {
                for (int sx = 0; sx < samplesPerAxis; ++sx) {
                    const double dx = (sx + 0.5) / samplesPerAxis - 0.5;
                    const double dy = (sy + 0.5) / samplesPerAxis - 0.5;
                    const ray sample = camera.generateRay(x + dx, y + dy);

                    // Uses Bronze's existing shadows, ambient light, and sky.
                    pixel += scene.ray_color(sample, maxDepth);
                }
            }

            pixel *= sampleWeight;
            fb.setPixel(x, y, color::clamp_color(pixel));
        }
    }

    fb.exportAsPNG(argc > 1 ? argv[1] : "silver_comparison_raytracer");
}

