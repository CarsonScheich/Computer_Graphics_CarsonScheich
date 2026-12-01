#pragma once

#include <GL/glew.h>
#include <string>

class Texture2D {
    public: 
    explicit Texture2D(const std::string& filename);
    ~Texture2D();

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;

    void bind() const;

    private:
    GLuint id_ = 0;
};
