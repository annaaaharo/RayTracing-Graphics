#include "Materials/Metal.hpp"


bool Metal::scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const
{
    vec3 hitPoint = r_in(t);


    //vec3 orientat = glm::dot(I, N) < 0.0f ? N : -N;
    vec3 reflected = glm::reflect(r_in.direction, normal);
    //float reflectionBias = glm::clamp(1e-4f * glm::length(hitPoint), 1e-4f, 1e-2f);
    r_out = Ray(hitPoint, reflected);
    attenuation = specular;
    
    return true;
    
}