#include "textureLoader.h"

#include <png++/png.hpp>
#include <vector>

Texture2D::Texture2D(const std::string& filename)
{
    png::image<png::rgb_pixel> image;
    image.read(filename);

    const auto width = image.get_width();
    const auto height = image.get_height();
    std::vector<float> pixels(static_cast<std::size_t>(width) * height * 3);

    std::size_t index = 0;
    for (std::size_t row = 0; row < height; ++row) {
        for (std::size_t col = 0; col < width; ++col) {
            const auto pixel = image[height - 1 - row][col];
            pixels[index++] = pixel.red / 255.0f;
            pixels[index++] = pixel.green / 255.0f;
            pixels[index++] = pixel.blue / 255.0f;
        }
    }

    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8,
                 static_cast<GLsizei>(width), static_cast<GLsizei>(height),
                 0, GL_RGB, GL_FLOAT, pixels.data());

    glBindTexture(GL_TEXTURE_2D, 0);
}

Texture2D::~Texture2D()
{
    glDeleteTextures(1, &id_);
}

void Texture2D::bind() const
{
    glBindTexture(GL_TEXTURE_2D, id_);
}