#pragma once

#include "ImageTexture.h"
#include "Shader.h"

class AtlasMaterial : public Shader {
public:
    AtlasMaterial(const ImageTexture& atlas, Tile tile,
                  bool flipUV = false)
        : atlas(atlas), tile(tile), flipUV(flipUV) {}

    color raycolor(const HitRecord& rec, const Light& light) const override {
        const double u = flipUV ? 1.0 - rec.u : rec.u;
        const double v = flipUV ? 1.0 - rec.v : rec.v;
        const color texel = atlas.sampleTile(tile, u, v);

        const vec3 toLight = unit_vector(light.getPosition() - rec.p);
        const double diffuse = std::max(0.0, dot(rec.normal, toLight));
        return texel * light.getIntensity() * diffuse;
    }

private:
    const ImageTexture& atlas;
    Tile tile;
    bool flipUV;
};