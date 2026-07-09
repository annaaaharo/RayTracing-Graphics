#include "GeometricObjects/Sphere.hpp"

Sphere::Sphere()
{
    center = vec3(0.0, 0.0, 0.0);
    radius = 1.0;
}

Sphere::Sphere(vec3 cen, float r)
{
    center = cen;
    radius = r;
}

Sphere::Sphere(vec3 cen, float r, vec3 color)
{
    center = cen;
    radius = r;
    material = make_shared<Lambertian>(color);
}

bool Sphere::hit(Ray &raig, float tmin, float tmax, HitData &hitData) const
{
    vec3 oc = raig.origin - center;
    float a = dot(raig.direction, raig.direction);
    float b = dot(oc, raig.direction);
    float c = dot(oc, oc) - radius * radius;
    float discriminant = b * b - a * c;
    if (discriminant > 0)
    {
        float temp = (-b - sqrt(discriminant)) / a;
        if (temp < tmax && temp > tmin)
        {
            hitData.t = temp;
            hitData.p = raig(temp);
            hitData.normal = (hitData.p - center) / radius;
            hitData.mat = material;
            return true;
        }
        temp = (-b + sqrt(discriminant)) / a;
        if (temp < tmax && temp > tmin)
        {
            hitData.t = temp;
            hitData.p = raig(temp);
            hitData.normal = (hitData.p - center) / radius;
            hitData.mat = material;
            return true;
        }
    }
    return false;
}

bool Sphere::allHits(Ray &raig, float tmin, float tmax, vector<HitData> &listHitDatas) const
{

    auto info = make_shared<HitData>();

    bool trobat = false;
    vec3 oc = raig.origin - center;
    float a = dot(raig.direction, raig.direction);
    float b = dot(oc, raig.direction);
    float c = dot(oc, oc) - radius * radius;
    float discriminant = b * b - a * c;
    //discriminant >0 dues interseccions
    //discriminant = 0 una intersecció tangent
    //discriminant < 0 no hi ha interseccions
    if (discriminant > 0)
    {
        //interseccio entrada
        float temp = (-b - sqrt(discriminant)) / a;
        if (temp < tmax && temp > tmin)
        {
            info->t = temp;
            info->p = raig(info->t);
            info->normal = (info->p - center) / radius;
            info->mat = material;
            listHitDatas.push_back(*info);
            trobat = true;
        }
        //interseccio sortida
        temp = (-b + sqrt(discriminant)) / a;
        if (temp < tmax && temp > tmin)
        {
            info->t = temp;
            info->p = raig(info->t);
            info->normal = (info->p - center) / radius;
            info->mat = material;
            listHitDatas.push_back(*info);
            trobat = true;
        }
    }
    return trobat;
}

bool Sphere::hitAny(Ray &raig, float tmin, float tmax) const
{
    vec3 oc = raig.origin - center;
    float a = dot(raig.direction, raig.direction);
    float b = dot(oc, raig.direction);
    float c = dot(oc, oc) - radius * radius;
    float discriminant = b * b - a * c;
    if (discriminant > 0)
    {
        float temp = (-b - sqrt(discriminant)) / a;
        if (temp < tmax && temp > tmin)
        {
            return true;
        }
        temp = (-b + sqrt(discriminant)) / a;
        if (temp < tmax && temp > tmin)
        {
            return true;
        }
    }
    return false;
}

void Sphere::update(int frame)
{
    // TODO: Cal ampliar-lo per a fer el update de l'esfera
    Animable::update(frame);
}

void Sphere::aplicaTG(shared_ptr<TG> t)
{
    if (dynamic_pointer_cast<TranslateTG>(t))
    {
        // Per ara només es fan les translacions
        vec4 c(center, 1.0);
        c = t->getTG() * c;
        center.x = c.x;
        center.y = c.y;
        center.z = c.z;
    }
    // TODO: Cal ampliar-lo per a acceptar Escalats
}
