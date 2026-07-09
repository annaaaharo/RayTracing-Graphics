#pragma once

#include "Shaders/Shader.hpp"

class BlinnPhongShader : public Shader
{
    vec3 kd;
    vec3 ks;
    float shininess;
public:
    BlinnPhongShader() {};
    BlinnPhongShader(const vec3 &diffuse, const vec3 &specular, float s) : kd(diffuse), ks(specular), shininess(s)  {};

    virtual void setDiffuse(const vec3 &diffuse) override { kd = diffuse; };
    virtual vec3 getDiffuse() const override { return kd; };

    virtual vec3 getSpecular() const override { return ks; };
    virtual void setSpecular(const vec3 &specular) override { ks = specular; };

    virtual float getShininess() const override { return shininess; };
    virtual void setShininess(float s) override { shininess = s; };

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light) const{
        
    
        vec3 N = normalize(normal);

        // Direcció cap a la llum (per PointLight)
        vec3 L = normalize(light->directionFrom(hitPoint));

        // Direcció cap a la càmera
        vec3 V = normalize(-ray.direction);

        // Half vector (Blinn)
        vec3 H = normalize(L + V);

        //vec3 ambientComponent = light->getIa() * ka; // Component ambient

        // DIFUSA
        float diff = glm::max(dot(N, L), 0.0f);

        // ESPECULAR
        float spec = pow(glm::max(dot(N, H), 0.0f), shininess);

    
        //atenuacio
        float attenuation = light->attenuation(hitPoint);

        // Color final per aquesta llum
        vec3 diffuseComponent  = getDiffuse()  * light->getId() * diff;
        vec3 specularComponent = getSpecular() * light->getIs() * spec;

        return attenuation * (diffuseComponent + specularComponent);
    }
 
};