#pragma once

#include "Shaders/Shader.hpp"

class NormalShading : public Shader
{
public:
    NormalShading() {};
    NormalShading(const vec3 &ambient) : Shader(ambient) {};

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light) const override
    {
        //return  vec3(0.0f, 1.0f, 0.0f);
        glm::vec3 n = glm::normalize(normal);
        return 0.5f * (n + glm::vec3(1.0f));
    }
};
