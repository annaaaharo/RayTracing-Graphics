#pragma once

#include "Materials/Material.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/random.hpp> // Per a glm::ballRand

class Transparent : public Material
{
private:
    vec3 kt; //Quanta llum e stransemt
    float nu_t; //index de refracció
    float dmax; //distancia màxima que pot recórrer el raig dins del material abans de ser absorbit
public:
    Transparent();
    Transparent(const vec3 &color);
    Transparent(const vec3 &a, const vec3 &d, const vec3 &s, const float shininess, const vec3 &kt, float nu_t, float dmax);
    //Transparent(const vec3 &a, const vec3 &d, const vec3 &s, const float shininess, const vec3 &kt, float nu_t, float dmax);
    virtual ~Transparent();

    virtual bool scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const override;

    virtual vec3 getDiffuse(vec2 point) const override;

    vec3 getKt() const { return kt; }
    float getNuT() const { return nu_t; }
    float getDmax() const { return dmax; }
};
