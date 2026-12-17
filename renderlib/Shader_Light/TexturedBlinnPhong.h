#pragma once

#include "ImageTexture.h"
#include "Shader.h"

#include <algorithm>
#include <cmath>

class TexturedBlinnPhong : public Shader {
public:
    TexturedBlinnPhong(const ImageTexture& albedoMap,
                       const ImageTexture& specularMap,
                       Tile tile, const point3& cameraPosition)
        : albedoMap(albedoMap), specularMap(specularMap),
          tile(tile), cameraPosition(cameraPosition) {}

    color raycolor(const HitRecord& rec, const Light& light) const override {
        const vec3 N = unit_vector(rec.normal);
        const vec3 L = unit_vector(light.getPosition() - rec.p);
        const double diffuse = std::max(0.0, dot(N, L));

        if (diffuse <= 0.0) {
            return color(0, 0, 0);
        }

        const color albedo = albedoMap.sampleTile(tile, rec.u, rec.v);
        const color mask = specularMap.sampleTile(tile, rec.u, rec.v);
        const color intensity = light.getIntensity();
        color result = albedo * intensity * diffuse;

        const vec3 V = unit_vector(cameraPosition - rec.p);
        const vec3 halfway = L + V;
        if (halfway.length() > 1e-8) {
            const vec3 H = unit_vector(halfway);
            constexpr double shininess = 32.0;
            constexpr double specularStrength = 0.8;
            const double highlight = std::pow(
                std::max(0.0, dot(N, H)), shininess
            );
            result += intensity * (specularStrength * mask.x() * highlight);
        }

        return result;
    }

private:
    const ImageTexture& albedoMap;
    const ImageTexture& specularMap;
    Tile tile;
    point3 cameraPosition;
};