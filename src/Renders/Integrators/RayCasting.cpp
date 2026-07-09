    #include "Integrators/RayCasting.hpp"
    #include <cmath>

    glm::vec3 RayCasting::trace(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config) const
    {
        // Implementació del traçador de rajos primaris
        // TODO: Cal implementar el codi per tenir en compte les interseccions del raig amb l'escena i
        // retornar el color associat al punt d'intersecció.
        // Fixeu-vos que teniu com atribut de la classe l'escena i el setup de configuració.
        // Per ara, es retorna un color depenent de la direcció del raig

        glm::vec3 pixelColor(1.0f);

        vec3 ray2 = normalize(ray.direction);
        //pixelColor = 0.5f * vec3(ray2.x + 1, ray2.y + 1, ray2.z + 1);

        //hem de comprovar si el raig interseca algun objecte(esfera) de l'escena
        HitData hit;

        scene->useBBAcceleration = config->boundingBoxActivated; // Activamos o desactivamos la aceleración con bounding boxes según la configuración
        static bool last = false;
        if (scene->useBBAcceleration != last) {
            std::cout << "Acceleracio BB: "
                    << (scene->useBBAcceleration ? "ON" : "OFF")
                    << std::endl;
            last = scene->useBBAcceleration;
        }
        // t min = 0.001f per evitar interseccions amb el mateix punt d'origen del raig (problema de self-intersection)
        // t max = inf per considerar totes les interseccions possibles
        if (scene->hit(ray, 0.001f, std::numeric_limits<float>::infinity(), hit)) {
            //si hi ha intersecció, el color del píxel serà el color de la intersecció
            ////pixelColor = hit.mat->getDiffuse();
            ////return pixelColor;
            /*
            auto shader = hit.mat->getShader();
            vec3 color = vec3(0.0f);
            for (auto &light : scene->lights) {
            vec3 local = shader->computeLocalModel(ray, hit.p, hit.normal, light);

            color += local;
            }
            return color;*/
            std::shared_ptr<Shader> shader = hit.mat->getShader();

            glm::vec3 color(0.0f);
    
            
            return scene->computeLocalLighting(ray, hit, config->shadowEnabled);
            
        }
        
        if (!config->backgroundEnabled)
        {
            return glm::vec3(1.0f);
        }

        if (config->backgroundEnabled)
        {
            if (config->backgroundType == 0)
            {
                // TODO Fitxa 1: fer un degradat usant els colors configurats en la GUI
                //normalitzem de -1,1 a 0,1 el valor de la y 
                float t = 0.5f * (ray2.y + 1.0f);

                //interpolació lineal entre els dos colors de fons
                pixelColor = (1.0f - t) * config->backgroundColorBottom + t * config->backgroundColorTop;


            }
            else if (config->backgroundImage != nullptr && config->backgroundType == IntegratorSetup::TEXTURE)
            {
                // TODO Fitxa 1: mostrar una textura de fons
                // Opcional: podeu intentar també fer un mapping esfèric (teniu pistes en l'apartat de homework de la fitxa 1)
                /*no angular
                glm::vec3 d = glm::normalize(ray.direction);
                glm::vec2 uv(0.5f * (d.x + 1.0f),
                0.5f * (d.y + 1.0f));
                return config->backgroundImage->getPixelColor(uv);*/
                //angular
                glm::vec3 d = glm::normalize(ray.direction);
                float u = 0.5f + std::atan2(d.x, d.z) / (2.0f * M_PI);
                float v = 1.0f - 0.5f * (d.y + 1.0f);
                v = 1.0f - v;

                glm::vec2 uv(u, v);
                return config->backgroundImage->getPixelColor(uv);

            }
        }
        return pixelColor;
    }
