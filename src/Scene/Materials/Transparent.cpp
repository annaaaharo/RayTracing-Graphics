#include "Materials/Transparent.hpp"

Transparent::Transparent()
    : Material(vec3(0.0f), vec3(1.0f), vec3(1.0f), 32.0f), kt(vec3(0.8f)), nu_t(1.5f), dmax(1.5f)
{
}

Transparent::Transparent(const vec3 &color) : Material(color)
{
    diffuse = color;
    shader = std::make_shared<ColorShader>(color);
    kt = vec3(0.8f);
    nu_t = 1.5f;
    dmax = 1.5f;
}

Transparent::Transparent(const vec3 &a, const vec3 &d, const vec3 &s, float sh,
                         const vec3 &ktValue, float nuTValue, float dmaxValue)
    : Material(a, d, s, sh), kt(ktValue), nu_t(nuTValue), dmax(dmaxValue)
{
}
Transparent::~Transparent()
{
}

bool Transparent::scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const
{
    vec3 p = r_in(t); //Punt de impacte
    vec3 I = normalize(r_in.direction); //Direcció del raig incident
    vec3 N = normalize(normal); //Normal geomètrica al punt d'impacte

    //Mirar si el raig entra o surt del material
    bool entrant = dot(I, N) < 0.0f;
    vec3 n = entrant ? N : -N;

    //Ara fem la relació dels index de refraciió
    float eta = entrant ? (1.0f / nu_t) : nu_t; //Fem servir la relació de llei de Snell. SI entra aire a material i sino material a aire.

    //Mirem la direcció transmesa
    vec3 T = glm::refract(I, n, eta);


    //Mirem si transmet el raig o si es reflecteix totalment, si true, no transmet i es reflecteix internament
    if(length(T) < 1e-6f) {
        vec3 R = glm::reflect(I, n);
        r_out = Ray(p - n*0.001f, R);
        attenuation = specular;
        return true;
    }


    //El raig es transmet, travessa el material i el seu color es pondera per kt
    r_out = Ray(p -n * 0.001f, T); 
    attenuation = kt;
    return true;
}

vec3 Transparent::getDiffuse(vec2 uv) const
{
    return diffuse;
}
