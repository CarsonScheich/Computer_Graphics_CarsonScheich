#include "renderlib.h"

#include <algorithm>
#include <exception>
#include <iostream>
#include <memory>



namespace {


void addQuad(Scene& scene, const ImageTexture& atlas, Tile tile,
             const point3& a, const point3& b,
             const point3& c, const point3& d) {
    const color white(1.0, 1.0, 1.0);

    scene.addObject(std::make_shared<Triangle>(
        a, b, c, white, std::make_shared<AtlasMaterial>(atlas, tile, false)
    ));

    scene.addObject(std::make_shared<Triangle>(
        c, d, a, white, std::make_shared<AtlasMaterial>(atlas, tile, true)
    ));
}

} // namespace

int main(int argc, char** argv) {
    try {
        const ImageTexture atlas(argc > 1 ? argv[1] : "castle_atlas.png");
        const ImageTexture world(argc > 2 ? argv[2] : "earth_daymap_2k.png");

        constexpr Tile wall{4, 72, 66, 135};
        constexpr Tile floor{3, 138, 35, 170};
        constexpr Tile worldspace(0,0, 2045, 1024);
        constexpr int width = 640;
        constexpr int height = 480;

        Framebuffer fb(height, width);
        Perspective camera(
            point3(0, 1.7, 3), vec3(0, -0.12, -1),
            1.6, 1.2, width, height, 1.0
        );
        camera.setDepthOfField(5, 6);

        Scene scene;
        scene.addLight(std::make_shared<Light>(
            point3(0, 3.4, 1), color(0.9, 0.9, 0.9)
        ));

        addQuad(scene, atlas, wall,
                point3(-4, 0, -5), point3(4, 0, -5),
                point3(4, 4, -5), point3(-4, 4, -5));

        scene.addObject(std::make_shared<Sphere>(
                point3(0, 1, -2),
                1.0,
                color(1, 1, 1),
                std::make_shared<AtlasMaterial>(world, worldspace)
        ));

        for (int x = -4; x < 4; x += 2) {
            for (int z = -5; z < 3; z += 2) {
                addQuad(scene, atlas, floor,
                        point3(x, 0, z + 2 ), point3(x + 2, 0, z + 2),
                        point3(x + 2, 0, z), point3(x, 0, z));
            }
        }

        constexpr int samplesPerPixel = 64;

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                color total(0.0, 0.0, 0.0);

                for (int sample = 0; sample < samplesPerPixel; ++sample) {
                    const ray r = camera.generateRay(x, y);
                    total += scene.ray_color(r, 1);
                }
        fb.setPixel(x, y, total * (1.0 / samplesPerPixel));
    }
}

fb.exportAsPNG("castle_ray5");
        std::cout << "Saved castle_ray4.png\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}