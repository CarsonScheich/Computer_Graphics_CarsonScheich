#include "renderlib.h"
#include "Shader_Light/AtlasMaterial.h"
#include "Shader_Light/GlowShader.h"
#include "Shader_Light/TexturedBlinnPhong.h"
#include "renderPreview.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <memory>
#include <numbers>

int main(int argc, char** argv) {
    try {
        constexpr int width = 640;
        constexpr int height = 480;
        constexpr int samplesPerPixel = 256;
        constexpr double focusDistance = 4.1;
        constexpr Tile earthTile{0, 0, 2048, 1024};

        const ImageTexture earthTexture(
            argc > 1 ? argv[1] : "earth_daymap_2k.png"
        );
        const ImageTexture earthSpecular(
            argc > 2 ? argv[2] : "earth_specular_map_2k.png"
        );

        Perspective camera(
            point3(0, 1.7, 3), vec3(0, -0.12, -1),
            1.6, 1.2, width, height, 1.0, -1.0
        );
        Framebuffer fb(height, width);
        Scene scene;

        auto matte = std::make_shared<Lambertian>();
        auto glow = std::make_shared<GlowShader>();
        auto earth = std::make_shared<TexturedBlinnPhong>(
            earthTexture, 
            earthSpecular, 
            earthTile, 
            camera.getposition()
        );

        scene.addLight(std::make_shared<Light>(
            point3(-3, 5, 2), color(0.9, 0.84, 0.72)
        ));
        scene.addLight(std::make_shared<Light>(
            point3(3, 2, -1), color(0.18, 0.28, 0.5)
        ));

        // Earth floats over a pedestal, with its visible surface in focus.
        scene.addObject(std::make_shared<Sphere>(
            point3(0, 1.45, -2.1), 1.05, color(1, 1, 1), earth
        ));
        scene.addObject(std::make_shared<Box>(
            point3(-0.8, 0, -2.9), point3(0.8, 0.25, -1.3),
            color(0.09, 0.13, 0.2), matte
        ));

        const point3 a(-15, 0, 3);
        const point3 b(15, 0, 3);
        const point3 c(15, 0, -20);
        const point3 d(-15, 0, -20);
        const color floorColor(0.045, 0.065, 0.1);

        scene.addObject(std::make_shared<Triangle>(a, b, c, floorColor, matte));
        scene.addObject(std::make_shared<Triangle>(a, c, d, floorColor, matte));
        scene.addObject(std::make_shared<Box>(
            point3(-15, 0, -14), point3(15, 10, -13.8),
            color(0.015, 0.025, 0.045), matte
        ));

        // A ring of distant lights blurs behind the globe.
        constexpr int lightCount = 32;
        for (int i = 0; i < lightCount; ++i) {
            const double angle = 2.0 * std::numbers::pi * i / lightCount;
            const bool accent = i % 4 == 0;

            scene.addObject(std::make_shared<Sphere>(
                point3(3.4 * std::cos(angle),
                       2.75 + 2.55 * std::sin(angle), -10.0),
                accent ? 0.13 : 0.075,
                accent ? color(0.9, 0.95, 1.0) : color(0.16, 0.55, 1.0),
                glow
            ));
        }

        // Two amber lights close to the lens show foreground blur.
        scene.addObject(std::make_shared<Sphere>(
            point3(-1.15, 1.0, 0.7), 0.085, color(1.0, 0.52, 0.1), glow
        ));
        scene.addObject(std::make_shared<Sphere>(
            point3(1.25, 1.35, 0.65), 0.075, color(1.0, 0.7, 0.24), glow
        ));

        const auto render = [&](double fNumber, const char* outputName){
            camera.setDepthOfField(focusDistance, fNumber);
            std::cout << "Rendering f/" << fNumber << std::endl;

        showRenderPreview(fb, [&](int x, int y) {
            color total(0.0, 0.0, 0.0);

            for (int sample = 0; sample < samplesPerPixel; ++sample) {
                const ray r = camera.generateRay(x, y);
                total += scene.ray_color(r, 1);
            }
            return total * (camera.getExposureMultiplier() / samplesPerPixel);
            // this is the old function return total * (1.0 / samplesPerPixel);
        });

            fb.exportAsPNG(outputName);
            std::cout << "Saved " << outputName << ".png\n";
        };

        render(1.4, "Expos_-1_f1_4");
       // render(8.0, "observatory_f8");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}