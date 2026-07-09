#pragma once
#include "Material.hpp"

#include <glm/glm.hpp>

class Metal : public Material
{
public:
    Metal() : Material() {}
    Metal(const vec3 &a, const vec3 &d, const vec3 &s, float sh)
        : Material(a, d, s, sh) {}

    Metal(const vec3 &d) : Material(d) {}

    virtual ~Metal() {}

    virtual bool scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const override;
};