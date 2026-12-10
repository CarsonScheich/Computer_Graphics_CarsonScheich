#include "renderlib.h"
#include <chrono>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "../OpenGL/GLWindow.h"
#include "renderPreview.h"

#include <atomic>
#include <thread>
#include <vector>


int main(int argc, char* argv[]) {

    // Image
    auto aspect_ratio = 1.0;
    int image_width = 1000;
    // Calculate the image height, and ensure that it's at least 1.
    int image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;
    Framebuffer fb(image_height , image_width);

    // Camera

Perspective camera(
    point3(4, 3, 1),   // camera position
    vec3(-4, -2, -4),    // view direction
    1.5,               // image plane width
    1.5,               // image plane height
    image_width,
    image_height,
    2                // focal length
);

Scene scene;

auto light1 = std::make_shared<Light>(point3(-5,8,5),color(.7,.6,.45));
scene.addLight(light1);

auto light2 = std::make_shared<Light>(point3(6, 7, 1),color(0.8, 0.8, 0.8));
scene.addLight(light2);

    auto BlinnPhong_ptr64 =
        std::make_shared<BlinnPhong>(camera, 64);

    auto BlinnPhong_ptr16 =
        std::make_shared<BlinnPhong>(camera, 16);  

    auto BlinnPhong_ptr32 =
        std::make_shared<BlinnPhong>(camera, 32); 

    auto Lambertian_ptr = 
        std::make_shared<Lambertian>();

     auto mirror_ptr = 
        std::make_shared<Mirror>();  

    auto normal_ptr = 
    std::make_shared<NormalShader>();
 
// ==========================================
// SCENE SETUP
// ==========================================


scene.addObject(std::make_shared<Box>(
    point3(-1, 0, -4),
    point3(1, 2, -2),
    color(1, 0.7, 0.1),
    Lambertian_ptr
));
//left
color white(1, 1, 1);

scene.addObject(std::make_shared<Box>(
    point3(-0.5, 1.45, -2),
    point3(0.5, 1.65, -1.9),
    white, Lambertian_ptr
));

scene.addObject(std::make_shared<Box>(
    point3(0.3, 1.05, -2),
    point3(0.5, 1.5, -1.9),
    white, Lambertian_ptr
));

scene.addObject(std::make_shared<Box>(
    point3(-0.1, 1.0, -2),
    point3(0.5, 1.2, -1.9),
    white, Lambertian_ptr
));

scene.addObject(std::make_shared<Box>(
    point3(-0.1, 0.65, -2),
    point3(0.1, 1.1, -1.9),
    white, Lambertian_ptr
));

scene.addObject(std::make_shared<Box>(
    point3(-0.1, 0.3, -2),
    point3(0.1, 0.5, -1.9),
    white, Lambertian_ptr
));
//right
scene.addObject(std::make_shared<Box>(
    point3(1, 1.45, -3.5),
    point3(1.1, 1.65, -2.5),
    white, Lambertian_ptr
));

scene.addObject(std::make_shared<Box>(
    point3(1, 1.05, -3.5),
    point3(1.1, 1.5, -3.3),
    white, Lambertian_ptr
));

scene.addObject(std::make_shared<Box>(
    point3(1, 1.0, -3.5),
    point3(1.1, 1.2, -2.9),
    white, Lambertian_ptr
));

scene.addObject(std::make_shared<Box>(
    point3(1, 0.65, -3.1),
    point3(1.1, 1.1, -2.9),
    white, Lambertian_ptr
));

scene.addObject(std::make_shared<Box>(
    point3(1, 0.3, -3.1),
    point3(1.1, 0.5, -2.9),
    white, Lambertian_ptr
));
auto bvhStart = std::chrono::steady_clock::now();

scene.buildBVH();

auto bvhEnd = std::chrono::steady_clock::now();

std::cerr << "BVH build time: "
          << std::chrono::duration<double>(bvhEnd - bvhStart).count()
          << " seconds\n";
/*
// CENTER MIRROR SPHERE
auto mirrorBall = std::make_shared<Sphere>(
    point3(0.0, -0.35, -7.5),
    1.15,
    color(1.0, 1.0, 1.0),
    mirror_ptr
);

// LEFT RED SPHERE
auto redBall = std::make_shared<Sphere>(
    point3(-3.0, -0.55, -8.0),
    0.95,
    color(1.0, 0.14, 0.22),
    Lambertian_ptr
);

// RIGHT BLUE SPHERE
auto blueBall = std::make_shared<Sphere>(
    point3(2.75, -0.55, -8.0),
    0.95,
    color(0.08, 0.55, 1.0),
    Lambertian_ptr
);

// BACK GOLD SPHERE
auto goldBall = std::make_shared<Sphere>(
    point3(-1.9, -0.75, -11.5),
    0.75,
    color(1.0, 0.72, 0.16),
    Lambertian_ptr
);


// ==========================================
// GRAY FLOOR (TWO TRIANGLES)
// ==========================================

auto floorA = std::make_shared<Triangle>(
    point3(-30.0, -1.5, -3.0),
    point3(30.0, -1.5, -3.0),
    point3(-30.0, -1.5, -40.0),
    color(0.45, 0.45, 0.45),
    Lambertian_ptr
);

auto floorB = std::make_shared<Triangle>(
    point3(30.0, -1.5, -3.0),
    point3(30.0, -1.5, -40.0),
    point3(-30.0, -1.5, -40.0),
    color(0.45, 0.45, 0.45),
    Lambertian_ptr
);

// ==========================================
// ADD OBJECTS TO SCENE
// ==========================================

scene.addObject(floorA);
scene.addObject(floorB);

scene.addObject(redBall);
scene.addObject(blueBall);
scene.addObject(goldBall);
scene.addObject(mirrorBall);

*/
    showRenderPreview(fb, [&](int x, int y) {
        constexpr int samplesPerAxis = 10;
        color sum(0.0, 0.0, 0.0);

        for (int p = 0; p < samplesPerAxis; ++p) {
            for (int q = 0; q < samplesPerAxis; ++q) {
                const double dx = (p + randomOffset()) / samplesPerAxis;
                const double dy = (q + randomOffset()) / samplesPerAxis;
                ray sample = camera.generateRay(x + dx, y + dy);
                sum += scene.ray_color(sample, 5);
            }
        }

    sum *= 1.0 / (samplesPerAxis * samplesPerAxis);
    return sum;
    });

    std::string output_name = (argc > 1) ? argv[1] : "render";
        auto renderEnd = std::chrono::steady_clock::now();


    fb.exportAsPNG(output_name);
    }