#pragma once

#include "Shader.h"

class GlowShader : public Shader {
public:
    bool needsLighting() const override {
        return false;
    }

    color raycolor(const HitRecord& rec) const override {
        return rec.hit_color;
    }
};