#pragma once

#include "Shaders/Shader.hpp"

class DiffuseShader : public Shader
{
    vec3 kd;
public:
    DiffuseShader() {};
    DiffuseShader(const vec3 &diffuse) : kd(diffuse)  {};

    virtual void setDiffuse(const vec3 &diffuse) override { kd = diffuse; };
    virtual vec3 getDiffuse() const override { return kd; };

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light) const override
    {
        // Normalitzar la normal
    vec3 n = normalize(normal);

    // Vector cap a la llum
    vec3 l = normalize(light->directionFrom(hitPoint));

    // Cosinus de l’angle
    float ndotl = glm::dot(n, l);

    // Evitar contribució negativa
    ndotl = glm::max(0.0f, ndotl);

    // Component difusa de la llum
    vec3 lightDiffuse = light->getId();  // Get the light color

    // Model de Lambert
    return kd * lightDiffuse * ndotl;
}
};
