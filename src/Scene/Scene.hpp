#pragma once

#include <random> // Llibreria per generar números aleatoris
#include <memory>
#include <vector>
#include <stdlib.h>
#include <iostream>

#include "Camera.hpp"

#include "GeometricObjects/Object.hpp"
#include "GeometricObjects/Sphere.hpp"
#include "GeometricObjects/Box.hpp"

#include "Lights/Light.hpp"
#include "Lights/PointLight.hpp"

#include "Utilities/TGs/TranslateTG.hpp"
#include "Utilities/Ray.hpp"
#include "Utilities/HitData.hpp"
#include "Utilities/Image.hpp"

#include "Materials/MaterialFactory.hpp"
#include "Shaders/ShaderFactory.hpp"


class Scene : public Hittable, public Animable
{

public:
    // Vector d'objectes continguts a l'escena
    vector<shared_ptr<Object>> objects;

    // Vector de llums contingudes la mon
    vector<shared_ptr<Light>> lights;

    // Gloabl ambient Light
    vec3 globalAmbientLight;

    // Camera
    shared_ptr<Camera> camera;

    Box sceneBounds; // Bounding box de l'escena
    bool hasSceneBounds = false; // Indica si s'ha calculat el bounding box de l'escena
    bool useBBAcceleration = false; // Indica si s'ha d'utilitzar l'acceleració amb bounding boxes
    Scene();
    virtual ~Scene() {};

    Scene &operator=(const Scene &other)
    {
        if (this != &other)
        { // Evitar autoassignació
            // Copiem els atributs
            this->objects = other.objects;
            this->lights = other.lights;
            this->camera = other.camera;
            this->globalAmbientLight = other.globalAmbientLight;
        }
        return *this; // Retornem *this per permetre assignacions encadenades
    }
    
    void addObject(shared_ptr<Object> obj) { objects.push_back(obj); updateSceneBounds();}

    vector<shared_ptr<Light>> getLights() const { return lights; };
    void addLight(shared_ptr<Light> l) { lights.push_back(l); }
    void addLightSource(vec3 pos, vec3 ambient, vec3 diffuse, vec3 specular)
    {
        if (lights.size() == 0)
        {
            auto light = make_shared<PointLight>(pos, ambient, diffuse, specular);
            lights.push_back(light);
        }
        else
        {
            lights[0]->setIa(ambient);
            lights[0]->setId(diffuse);
            lights[0]->setIs(specular);
            if (lights[0] == dynamic_pointer_cast<PointLight>(lights[0]))
            {
                dynamic_pointer_cast<PointLight>(lights[0])->setPos(pos);
            }
        }
    }
    void updateLights(const vector<PointLight> &newLights);
    
    void setGlobalAmbientLight(const vec3 &newGlobalAmbient) { globalAmbientLight = newGlobalAmbient; }

    void setCamera(shared_ptr<Camera> c) { camera = c; }

    // Inicialitzacions de l'escena
    void init();
    void generateRandomSpheres(int numSpheres);
    void generateAnimation(int numFrames);

    // TODO
    // Funcio que calcula la interseccio del raig r amb l'escena. Guarda la informacio
    // del punt d'interseccio més proper a t_min del Raig, punt que està entre t_min i t_max del Raig.
    // Retorna cert si existeix la interseccio, fals, en cas contrari. A HitData es retorna la
    // informació de la intersecció, en cas que existeixi.
    virtual bool hit(Ray &r, float tmin, float tmax, HitData &info) const override;

    // TODO
    // Funcio que calcula si el raig r interseca algun objecte de l'escena entre tmin i tmax.
    virtual bool hitAny(Ray &r, float tmin, float tmax) const override;

    // TODO
    // Mètode que retorna totes les interseccions que es troben al llarg del raig entre tmin i tmax
    virtual bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitData) const override;

    bool isInShadow(vec3 point, vec3 normal, const shared_ptr<Light> &light) const;
    vec3 computeLocalLighting(Ray ray, HitData &info, bool shadowEnabled) const;
    float shadowFactor(vec3 point, vec3 normal, const shared_ptr<Light> &light) const;

    // TODO OPTIONAL: Funcions per animar
    void update(int nframe) override;
    void aplicaTG(shared_ptr<TG> tg) override;

    void clear()
    {
        objects.clear();
        lights.clear();
        hasSceneBounds = false;
    }

    float computeShadow(const HitData &hit, const shared_ptr<Light> &light) const
    {
        //vec3 wi = light->directionFrom(hit.p);
        //float maxDist = light->distanceFrom(hit.p);
        /*if (inShadow(hit.p, wi, maxDist))
        {
            return 0.0f;
        }*/
        return shadowFactor(hit.p, hit.normal, light);
    }

    bool inShadow(vec3 point, vec3 lightDir, float maxDist) const
    {
        Ray shadowRay(point + lightDir * 0.001f, lightDir);
        HitData tempHit;
        if (hitAny(shadowRay, 0.001f, maxDist))
        {
            return true;
        }
        return false;
    }

    void updateSceneBounds();
};
