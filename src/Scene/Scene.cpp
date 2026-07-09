#include "Scene.hpp"
#include "NormalShader.hpp"
#include "Triangle.hpp"
#include <algorithm>

Scene::Scene()
{
    camera = make_shared<Camera>();
    //globalAmbientLight = vec3(0.0f, 0.0f, 0.0f);
    globalAmbientLight = vec3(1.0f, 1.0f, 1.0f);
    objects.clear();
    // Per la creació d'una escena inicial. Es pot modificar aquest mètode per a generar les esferes o els objectes que es vulguin.
    init();
}

bool Scene::hit(Ray &r, float tmin, float tmax, HitData &info) const
{
    info.t = tmax; // Inicializamos info.t con el valor máximo permitido
    //bool hitAnything = false; // Variable para rastrear si se ha encontrado alguna intersección
    // TODO FITXA 1: Heu de codificar la vostra solucio per aquest metode substituint el 'return false'
    // Una possible solucio es cridar el mètode "hit" per a tots els objectes i quedar-se amb la interseccio
    // mes propera a l'observador entre tmin i tmax, en el cas que n'hi hagi més d'una.
    // Si un objecte es intersecat pel raig, cal actualitzar la variable HitData
    /*for(const auto& obj : objects) {
        HitData tempInfo;
        if (obj->hit(r, tmin, tmax, tempInfo)) {
            hitAnything = true; // Se ha encontrado al menos una intersección
            if (tempInfo.t <= info.t) { // Si aquesta intersecció és más cercana que la anterior
                info = tempInfo; // Actualizamos la información de la intersección más cercana
            }
        }
    }*/
   

    HitData tempInfo;
    bool hitAnything = false;
    float closestSoFar = tmax;
    if (useBBAcceleration && hasSceneBounds) {
        HitData bbHit;
        if (!sceneBounds.hit(r, tmin, tmax, bbHit)) return false;
    }

    for(const auto& obj : objects) {
        if (obj->hit(r, tmin, closestSoFar, tempInfo)) {
            hitAnything = true; // Se ha encontrado al menos una intersección
            closestSoFar = tempInfo.t; // Actualizamos el valor máximo permitido para la próxima intersección
            info = tempInfo; // Actualizamos la información de la intersección más cercana
        }
    }

    return hitAnything;
}

bool Scene::hitAny(Ray &r, float tmin, float tmax) const
{
    // TODO FITXA 2:
    // Heu de codificar la vostra solucio per aquest metode substituint el 'return false'
    // Una possible solucio es cridar el mètode "hitAny" per a tots els objectes i retornar cert
    // en el moment que un objecte es intersecat pel raig entre tmin i tmax. Si cap objecte es intersecat, cal retornar fals.
    for(const auto& obj : objects) {
        if (obj->hitAny(r, tmin, tmax)) {
            return true; // Se ha encontrado al menos una intersección
        }
    }
    return false;
}
bool Scene::allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const
{
    // TODO OPCIONAL FITXA 3-FITXA 4:
    // Heu de codificar la vostra solucio per aquest metode substituint el 'return false'
    // Si un objecte es intersecat pel raig entre tmin i tmax, el parametre  de tipus HitData conte
    // la informació sobre la interseccio.
    // Cada vegada que s'intersecta un objecte s'ha d'afegir un nou HitData a la llista de HitDatas
    listHitDatas.clear();
    for (const auto& obj : objects) {
        vector<HitData> tempHits;
        if (obj->allHits(r, tmin, tmax, tempHits)) {
            listHitDatas.insert(listHitDatas.end(), tempHits.begin(), tempHits.end());
        }
    }
    std::sort(listHitDatas.begin(), listHitDatas.end(), [](const HitData& a, const HitData& b) {
        return a.t < b.t; // Ordenamos por el valor de t para tener las intersecciones más cercanas primero
    });


    return !listHitDatas.empty();
}
bool Scene::isInShadow(vec3 point, vec3 normal, const shared_ptr<Light> &light) const
{
    vec3 lightDir = glm::normalize(light->directionFrom(point));
    vec3 N = glm::normalize(normal);
    if (glm::dot(N, lightDir) < 0.0f) N = -N;

    float shadowBias = glm::clamp(1e-4f * glm::length(point), 1e-4f, 1e-2f);
    Ray shadowRay(point + lightDir * shadowBias, lightDir);

    float maxDist = light->distanceFrom(point) - shadowBias;
    if (maxDist <= 0.0f) return false;

    for (const auto &obj : objects) {
        if (obj->hitAny(shadowRay, shadowBias, maxDist)) return true;
    }
    return false;
}

float Scene::shadowFactor(vec3 point, vec3 normal, const shared_ptr<Light> &light) const {
    vec3 lightDir = light->directionFrom(point);
    Ray shadowRay(point + normal * 0.01f, lightDir);

    float maxDistToLight = light->distanceFrom(point);

    vector<HitData> hits;
    if (!allHits(shadowRay, 0.001f, maxDistToLight, hits))
    {
        return 1.0f; // no hi ha cap objecte entre el punt i la llum
    }

    float factor = 1.0f;

    for (size_t i = 0; i + 1 < hits.size(); )
    {
        auto transparentMat = dynamic_pointer_cast<Transparent>(hits[i].mat);

        // Si no és transparent, fa ombra total
        if (!transparentMat)
        {
            return 0.0f;
        }

        // Suposem que hits[i] = entrada i hits[i+1] = sortida
        float d = hits[i + 1].t - hits[i].t;

        float dmax = transparentMat->getDmax();

        // Evitem divisions rares
        if (dmax <= 0.0f)
        {
            return 0.0f;
        }
        float localFactor = 1.0f - d / dmax;
        localFactor = glm::clamp(localFactor, 0.0f, 1.0f);
        factor *= localFactor;

        // Si ja no passa llum, podem parar
        if (factor <= 0.0f)
        {
            return 0.0f;
        }

        i += 2;
    }

    return factor;
}

/*
bool Scene::isInShadow(vec3 point, vec3 normal, const shared_ptr<Light> &light) const
{
    vec3 lightDir = light->directionFrom(point);
    Ray shadowRay(point + normal * 0.001f, lightDir);

    float maxDist = light->distanceFrom(point);

    for (const auto &obj : objects)
    {
        if (obj->hitAny(shadowRay, 0.001f, maxDist))
        {
            return true;
        }
    }
    return false;
}*/

void Scene::init()
{
    objects.clear();
    /*
    lights.clear();
    lights.push_back(std::make_shared<PointLight>(
        glm::vec3(2.0f, 8.0f, 1.0f),
        glm::vec3(0.1f, 0.1f, 0.1f),   // Ia
        glm::vec3(0.7f, 0.7f, 0.7f),   // Id
        glm::vec3(1.0f, 1.0f, 1.0f),   // Is
        1.0f, 0.0f, 0.01f //atenuació a, b i c
    ));*/
    
     // Esfera vermella
    objects.push_back(std::make_shared<Sphere>(
        glm::vec3(0.0f, -0.3f, -5.0f),
        1.0f,
        glm::vec3(1.0f, 0.0f, 0.0f)
    ));
    objects[0]->setMaterial(MaterialFactory::getInstance().createMaterial(
        glm::vec3(0.2f, 0.2f, 0.2f),         // ka
        glm::vec3(1.0f, 0.0f, 0.0f),         // kd
        glm::vec3(1.0f, 1.0f, 1.0f),         // ks
        10.0f,                               // shininess
        1.0f,
        MaterialFactory::LAMBERTIAN
    ));

    // TO DO FITXA 1: PPots modificar aquest mètode per afegir les esferes inicials.    
    // Esfera blava
    objects.push_back(std::make_shared<Sphere>(
        glm::vec3(-3.0f, 1.0f, -5.0f),
        1.5f,
        glm::vec3(0.0f, 0.0f, 1.0f)
    ));
    objects[1]->setMaterial(MaterialFactory::getInstance().createMaterial(
        glm::vec3(0.2f, 0.2f, 0.2f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        10.0f,
        1.0f,
        MaterialFactory::LAMBERTIAN
    ));

    // Esfera verda
    objects.push_back(std::make_shared<Sphere>(
        glm::vec3(2.5f, 1.0f, -6.0f),
        2.0f,
        glm::vec3(0.0f, 1.0f, 0.0f)
    ));
    objects[2]->setMaterial(MaterialFactory::getInstance().createMaterial(
        glm::vec3(0.2f, 0.2f, 0.2f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        10.0f,
        1.0f,
        MaterialFactory::LAMBERTIAN
    ));

    // Terra (esfera gran)
    objects.push_back(std::make_shared<Sphere>(
        glm::vec3(0.0f, -100.5f, -5.0f),
        95.0f,
        glm::vec3(0.8f, 0.8f, 0.0f)
    ));
    objects[3]->setMaterial(MaterialFactory::getInstance().createMaterial(
        glm::vec3(0.2f, 0.2f, 0.2f),
        glm::vec3(0.8f, 0.8f, 0.0f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        10.0f,
        1.0f,
        MaterialFactory::LAMBERTIAN
    ));

    // bola metalica
    objects.push_back(std::make_shared<Sphere>(
        glm::vec3(0.0f, 1.0f, -4.0f),
        1.0f,
        glm::vec3(0.8f, 0.8f, 0.8f)
    ));

    objects[4]->setMaterial(
        MaterialFactory::getInstance().createMaterial(
            glm::vec3(0.1f),
            glm::vec3(0.3f),
            glm::vec3(1.0f),
            50.0f,
            1.0f,
            MaterialFactory::METAL
    ));

    // bounding box de l'escena
     /*
    objects.push_back(std::make_shared<Box>(
        glm::vec3(-1.0f, 0.0f, -6.0f),
        glm::vec3( 1.0f, 2.0f, -4.0f)
    ));
    objects[4]->setMaterial(MaterialFactory::getInstance().createMaterial(
        glm::vec3(0.2f, 0.2f, 0.2f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        10.0f,
        1.0f,
        MaterialFactory::LAMBERTIAN
    ));
    */


    for (auto &obj : objects)
    {
        auto shader = ShaderFactory::getInstance().createShader(ShaderFactory::BLINNPHONG);
        shader->setAmbient(obj->getMaterial()->getAmbient());
        shader->setDiffuse(obj->getMaterial()->getDiffuse());
        shader->setSpecular(obj->getMaterial()->getSpecular());
        shader->setShininess(obj->getMaterial()->getShininess());
        obj->getMaterial()->setShader(shader);
    }
    

    updateSceneBounds();


}

void Scene::generateRandomSpheres(int numSpheres)
{
    // TODO OPCIONAL: Es pot modificar aquest mètode
    // per a generar les esferes o els objectes que es vulguin o com es vulguin

    objects.clear(); // Neteja els objectes anteriors

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> posDist(-5.0f, 5.0f); // Distribució per posició
    std::uniform_real_distribution<float> radDist(0.5f, 1.5f);  // Distribució per radi
    std::uniform_real_distribution<float> colDist(0.0f, 1.0f);  // Distribució per color

    for (int i = 0; i < numSpheres; ++i)
    {
        glm::vec3 center(posDist(gen), posDist(gen), posDist(gen) - 4.0f);
        float radius = radDist(gen);
        glm::vec3 color(colDist(gen), colDist(gen), colDist(gen));

        objects.push_back(std::make_shared<Sphere>(center, radius, color));
        int lastIndex = objects.size() - 1;
        objects[lastIndex]->setMaterial(MaterialFactory::getInstance().createMaterial(color, color, glm::vec3(1.0f), 10.0f, 1.0f, MaterialFactory::LAMBERTIAN));
        auto shader = ShaderFactory::getInstance().createShader(ShaderFactory::DIFFUSE);
        //shader->setAmbient(objects[lastIndex]->getMaterial()->getAmbient());
        shader->setDiffuse(objects[lastIndex]->getMaterial()->getDiffuse());
        shader->setSpecular(objects[lastIndex]->getMaterial()->getSpecular());
        shader->setShininess(objects[lastIndex]->getMaterial()->getShininess());
        objects[lastIndex]->getMaterial()->setShader(shader);
    }
    objects.push_back(std::make_shared<Sphere>(glm::vec3(0.0f, -100.5f, -5.0f), 95.0f, glm::vec3(0.8f, 0.8f, 0.0f))); // Esfera gran
    int lastIndex = objects.size() - 1;
    objects[lastIndex]->setMaterial(MaterialFactory::getInstance().createMaterial(glm::vec3(0.2, 0.2, 0.2), glm::vec3(0.8f, 0.8f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), 10.00, 1.0f, MaterialFactory::LAMBERTIAN));
    auto shader = ShaderFactory::getInstance().createShader(ShaderFactory::DIFFUSE);
    //shader->setAmbient(objects[lastIndex]->getMaterial()->getAmbient());
    shader->setDiffuse(objects[lastIndex]->getMaterial()->getDiffuse());
    shader->setSpecular(objects[lastIndex]->getMaterial()->getSpecular());
    shader->setShininess(objects[lastIndex]->getMaterial()->getShininess());
    objects[lastIndex]->getMaterial()->setShader(shader);

    updateSceneBounds();
}

void Scene::updateLights(const vector<PointLight> &newLights)
{
    lights.clear();
    for (const auto &light : newLights)
    {
        lights.push_back(make_shared<PointLight>(light));
    }
}

vec3 Scene::computeLocalLighting(Ray ray, HitData &info, bool shadowEnabled) const
{
    // TO DO OPCIONAL: un material pot tenir més d'un shader. 
    vec3 resultat(0.0f);
    auto shader = info.mat->getShader();
    
    //ambient global
    resultat += info.mat->getAmbient() * globalAmbientLight;
    

    for(const auto& light : lights) {
        float shadowFactor = 1.0f;
        if (shadowEnabled) {
            
            shadowFactor = computeShadow(info, light); 
        }
        resultat += shadowFactor * shader->computeLocalModel(ray, info.p, info.normal, light) + info.mat->getAmbient() * light->getIa();

        // Volem que quan shadowFactor sigui 0, aleshores el resultat sigui vermell
        // I quan sigui 1, el resultat sigui el mateix

        //resultat = shadowFactor *(shader->computeLocalModel(ray, info.p, info.normal, light) + info.mat->getAmbient() * light->getIa()) + (1-shadowFactor)*glm::vec3(1.0f, 0.0f, 0.0f);
        
        
    
    }
    return resultat; 
}

void Scene::generateAnimation(int numFrames)
{
    float tx = 0.1f;
    float ty = 0.05f;
    float tz = 0.0f;
    for (auto o : objects)
    {
        glm::vec3 t = glm::vec3(tx, ty, tz);
        auto animation = make_shared<Animation>();
        animation->frameIni = 0;
        animation->frameFinal = numFrames;
        animation->transf = make_shared<TranslateTG>(t);
        o->addAnimation(animation);
    }

    // TODO OPCIONAL: fer les animacions que es desitgin de forma
    // procedural amb els objectes
}

void Scene::update(int nframe)
{
    for (unsigned int i = 0; i < objects.size(); i++)
    {
        objects[i]->update(nframe);
    }
}

void Scene::aplicaTG(shared_ptr<TG> tg)
{
    // TODO OPCIONAL: aplicar una transformació a tota l'escena, si es desitja
}

void Scene::updateSceneBounds()
{
    if (objects.empty())
    {
        hasSceneBounds = false;
        return;
    }

    vec3 globalMin(FLT_MAX);
    vec3 globalMax(-FLT_MAX);
    bool foundFiniteObject = false;

    for (const auto &obj : objects)
    {
        auto sphere = dynamic_pointer_cast<Sphere>(obj);
        auto box = dynamic_pointer_cast<Box>(obj);
        
        if (sphere) {
            vec3 center = sphere->getCenter();
            float radius = sphere->getRadius();
            globalMin = glm::min(globalMin, center - vec3(radius));
            globalMax = glm::max(globalMax, center + vec3(radius));
            foundFiniteObject = true;
        } else if (box) {
            globalMin = glm::min(globalMin, box->getMin());
            globalMax = glm::max(globalMax, box->getMax());
            foundFiniteObject = true;
        }
    }

    if (foundFiniteObject) {
        sceneBounds = Box(globalMin, globalMax);
        hasSceneBounds = true;
    } else {
        hasSceneBounds = false;
    }
}
