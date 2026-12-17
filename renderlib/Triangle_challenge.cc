#include "renderlib.h"

#include <chrono>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>

int main(int argc, char** argv) {
    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();

    if (argc > 2) {
        std::cerr << "Usage: TriangleChallenge [path-to-trilist.dat]\n";
        return 1;
    }

    const char* dataPath = argc == 2
        ? argv[1]
        : "../../triangleChallenge/trilist.dat";

    std::ifstream input(dataPath);
    if (!input) {
        std::cerr << "Could not open triangle data: " << dataPath << '\n';
        return 1;
    }

    // The file stores comma-separated x, y, z coordinates.
    std::vector<double> coordinates;
    for (double value; input >> value;) {
        coordinates.push_back(value);
        if (input.peek() == ',') {
            input.get();
        }
    }

    constexpr std::size_t coordinatesPerTriangle = 9;
    constexpr std::size_t expectedTriangleCount = 69666;
    if (coordinates.size() != expectedTriangleCount * coordinatesPerTriangle) {
        std::cerr << "Expected data for " << expectedTriangleCount
                  << " triangles but read " << coordinates.size()
                  << " coordinates.\n";
        return 1;
    }

    const auto loaded = Clock::now();

    Scene scene;
    auto matte = std::make_shared<Lambertian>();
    const color bunnyColor(0.7, 0.8, 0.9);

    // Every three vertices define one triangle.
    for (std::size_t i = 0; i < coordinates.size(); i += coordinatesPerTriangle) {
        const point3 a(coordinates[i], coordinates[i + 1], coordinates[i + 2]);
        const point3 b(coordinates[i + 3], coordinates[i + 4], coordinates[i + 5]);
        const point3 c(coordinates[i + 6], coordinates[i + 7], coordinates[i + 8]);

        scene.addObject(std::make_shared<Triangle>(a, b, c, bunnyColor, matte));
    }

    scene.addLight(std::make_shared<Light>(point3(3, 4, 4), color(1, 1, 1)));
    const auto constructed = Clock::now();

    scene.buildBVH();
    const auto ready = Clock::now();

    constexpr int size = 512;
    Perspective camera(point3(0, 0, 5), vec3(0, 0, -1), 1, 1, size, size, 1);
    Framebuffer fb(size, size);

    // OpenMP assigns rows to threads. Each pixel gets one ray.
    #pragma omp parallel for schedule(dynamic)
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const ray r = camera.generateRay(x, y);
            fb.setPixel(x, y, scene.ray_color(r, 1));
        }
    }

    const auto rendered = Clock::now();
    fb.exportAsPNG("triangle_challenge");
    const auto saved = Clock::now();

    const auto seconds = [](auto begin, auto end) {
        return std::chrono::duration<double>(end - begin).count();
    };

    std::cout << "Triangles: " << expectedTriangleCount << '\n'
              << "Load: " << seconds(start, loaded) << " s\n"
              << "Construct: " << seconds(loaded, constructed) << " s\n"
              << "BVH: " << seconds(constructed, ready) << " s\n"
              << "Render: " << seconds(ready, rendered) * 1000.0 << " ms\n"
              << "Total through PNG save: " << seconds(start, saved) << " s\n"
              << "Saved triangle_challenge.png\n";
}