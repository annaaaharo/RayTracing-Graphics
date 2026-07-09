#include "Integrators/RayTracing.hpp"
#include <cmath>
#include "Materials/Transparent.hpp"
// El mètode públic inicia la recursivitat
glm::vec3 RayTracing::trace(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config) const 
{
    scene->useBBAcceleration= config->boundingBoxActivated;
    return traceRecursive(ray, scene, config, config->maxDepth);
}

glm::vec3 RayTracing::traceRecursive(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config, int depth) const
{
    // CAS TRIVIAL: Aturem la recursivitat
    if (depth <= 0) {
        return glm::vec3(0.0f);
    } 

    HitData hitData = HitData();

    if (scene->hit(ray, ray.tmin, ray.tmax, hitData))
    {
        // 1. Càlcul de la il·luminació local (Directa + Ambient)
        // Sumem la llum ambient global de l'escena per evitar siluetes negres
        glm::vec3 localColor = scene->computeLocalLighting(ray, hitData, config->shadowEnabled);

        // 2. CAS RECURSIU: Raigs secundaris
        Ray secondaryRay;
        glm::vec3 attenuation;

        // Intentem dispersar el raig segons el material
        // Nota: He usat hitData complet, ja que el scatter sol necessitar el punt hitData.p
        if (hitData.mat->scatter(ray, hitData.t, hitData.normal, attenuation, secondaryRay)){
            
            std::shared_ptr<Transparent> matTransparent = std::dynamic_pointer_cast<Transparent>(hitData.mat);
            
            glm::vec3 finalColor;

            if (matTransparent && glm::distance(attenuation, matTransparent->getKt()) < 0.0001f)
            {
                glm::vec3 kt = matTransparent->getKt();
                finalColor = localColor * (glm::vec3(1.0f) - kt) + kt * traceRecursive(secondaryRay, scene, config, depth - 1);
            } else {
                // NO ÉS TRANSPARENT
                finalColor = localColor + attenuation * traceRecursive(secondaryRay, scene, config, depth - 1);
            }
            
            // Clamp the final result to make sure it doesn't exceed 1.0 (pure white)
            return finalColor;
        }


        return localColor;
    }
    else
    {
        // CAS ON EL RAIG NO TOCA RES

        if (!config->backgroundEnabled) {
            return glm::vec3(1.0f);
        }
        
        // Si és un raig secundari i el background està desactivat, retornem la llum ambient global
        if (depth < config->maxDepth && !config->backgroundEnabled) {
            return scene->globalAmbientLight;
        }

        // Càlcul del color de fons (Degradat o Imatge)
        glm::vec3 backgroundColor(0.0f);
        vec3 dir = normalize(ray.direction);

        if (config->backgroundType == 0) { // Degradat
            float t = 0.5f * (dir.y + 1.0f);
            backgroundColor = (1.0f - t) * config->backgroundColorBottom + t * config->backgroundColorTop;
        }
        else if (config->backgroundType == 1 && config->backgroundImage != nullptr) { // Imatge
            float theta = atan2(dir.z, dir.x);
            float phi = asin(dir.y);
            float u = (theta / (2.0f * M_PI)) + 0.5f;
            float v = (phi / M_PI) + 0.5f;
            backgroundColor = config->backgroundImage->getPixelColor(glm::vec2(u, v));
        }
        return backgroundColor;
    }
}
