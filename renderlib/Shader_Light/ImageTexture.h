#pragma once

#include <algorithm>
#include <cstddef>
#include <png++/png.hpp>
#include <string>

#include "color.h"  // Use the path your shader already uses

struct Tile {
    int left, top, right, bottom;  // Right and bottom are exclusive.
};


class ImageTexture {
public:
    explicit ImageTexture(const std::string& filename)
        : image(filename) {}


    color sampleTile(Tile tile, double u, double v) const {
        u = std::clamp(u, 0.0, 1.0);
        v = std::clamp(v, 0.0, 1.0);

        const auto x = static_cast<std::size_t>(
            tile.left + u * (tile.right - tile.left - 1) + 0.5
        );
        const auto y = static_cast<std::size_t>(
            (tile.bottom - 1) - v * (tile.bottom - tile.top - 1) + 0.5
        );

        const auto pixel = image.get_pixel(x, y);
        return color(pixel.red / 255.0, pixel.green / 255.0, pixel.blue / 255.0);
    }

private:
    png::image<png::rgb_pixel> image;
};