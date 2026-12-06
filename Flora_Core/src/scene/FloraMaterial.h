#ifndef FLORAMATERIAL_H
#define FLORAMATERIAL_H

#include <glm/glm.hpp>
#include "../PAL/RHI/FloraTexture2D.h"
#include "../PAL/RHI/FloraSampler.h"

struct FloraMaterial {
    FloraTexture2D* albedoMap = nullptr;
    FloraTexture2D* normalMap = nullptr;
	FloraTexture2D* metallicMap = nullptr;
	FloraTexture2D* ambientOcclusionMap = nullptr;
    FloraSampler* sampler = nullptr;

    glm::vec3 tintColor = glm::vec3(1.0f);
    float specularStrength = 0.6f;
    float shininess = 32.0f;

    FloraMaterial() = default;
    FloraMaterial(FloraTexture2D* tex,
        FloraSampler* smp, float spec = 0.6f,
        float shine = 32.0f,
        FloraTexture2D* norm = nullptr, FloraTexture2D* metallic = nullptr,
        FloraTexture2D* ao = nullptr)
        : albedoMap(tex),
        normalMap(norm),
        metallicMap(metallic),
        ambientOcclusionMap(ao),
        sampler(smp),
        specularStrength(spec),
        shininess(shine) {
    }
};

#endif // !FLORAMATERIAL_H

