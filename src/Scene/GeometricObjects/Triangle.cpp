#include "GeometricObjects/Triangle.hpp"
#include "Triangle.hpp"

Triangle::Triangle()
{
    v0 = vec3(0.0, 0.0, 0.0);
    v1 = vec3(1.0, 0.0, 0.0);
    v2 = vec3(0.0, 1.0, 0.0);
    normal = cross(v1 - v0, v2 - v1);
}

Triangle::Triangle(vec3 v0, vec3 v1, vec3 v2)
{
    this->v0 = v0;
    this->v1 = v1;
    this->v2 = v2;
    normal = cross(v1 - v0, v2 - v1);
}


Triangle::Triangle(vec3 v0, vec3 v1, vec3 v2, vec3 color)
{
    this->v0 = v0;
    this->v1 = v1;
    this->v2 = v2;
    normal = cross(v1 - v0, v2 - v1);
    material = make_shared<Lambertian>(color);
}

bool Triangle::hit(Ray &raig, float tmin, float tmax, HitData &hitData) const
{
    const float EPSILON = 0.0001f;
    vec3 edge1 = v1 - v0;
    vec3 edge2 = v2 - v0;
    vec3 h = cross(raig.direction, edge2);
    float a = dot(edge1, h);
    
    if (fabs(a) < EPSILON)
        return false;
    
    float f = 1.0f / a;
    vec3 s = raig.origin - v0;
    float u = f * dot(s, h);
    
    if (u < 0.0f || u > 1.0f)
        return false;
    
    vec3 q = cross(s, edge1);
    float v = f * dot(raig.direction, q);
    
    if (v < 0.0f || u + v > 1.0f)
        return false;
    
    float t = f * dot(edge2, q);
    
    if (t < tmax && t > tmin)
    {
        hitData.t = t;
        hitData.p = raig(t);
        hitData.normal = normal;
        hitData.mat = material;
        return true;
    }
    
    return false;
}

bool Triangle::allHits(Ray &raig, float tmin, float tmax, vector<HitData> &listHitDatas) const
{
    HitData hitData;
    if (hit(raig, tmin, tmax, hitData))
    {
        listHitDatas.push_back(hitData);
        return true;
    }
    return false;
}

bool Triangle::hitAny(Ray &raig, float tmin, float tmax) const
{
    const float EPSILON = 0.0001f;
    vec3 edge1 = v1 - v0;
    vec3 edge2 = v2 - v0;
    vec3 h = cross(raig.direction, edge2);
    float a = dot(edge1, h);
    
    if (fabs(a) < EPSILON)
        return false;
    
    float f = 1.0f / a;
    vec3 s = raig.origin - v0;
    float u = f * dot(s, h);
    
    if (u < 0.0f || u > 1.0f)
        return false;
    
    vec3 q = cross(s, edge1);
    float v = f * dot(raig.direction, q);
    
    if (v < 0.0f || u + v > 1.0f)
        return false;
    
    float t = f * dot(edge2, q);
    
    if (t < tmax && t > tmin)
    {
        return true;
    }
    
    return false;
    
}

void Triangle::update(int frame)
{
    // TODO: Cal ampliar-lo per a fer el update del triangle
    Animable::update(frame);
}

void Triangle::aplicaTG(shared_ptr<TG> t)
{
    if (dynamic_pointer_cast<TranslateTG>(t))
    {
        // Per ara només es fan les translacions
        vec4 v0_4(v0, 1.0);
        vec4 v1_4(v1, 1.0);
        vec4 v2_4(v2, 1.0);

        v0_4 = t->getTG() * v0_4;
        v1_4 = t->getTG() * v1_4;
        v2_4 = t->getTG() * v2_4;

        v0.x = v0_4.x;
        v0.y = v0_4.y;
        v0.z = v0_4.z;

        v1.x = v1_4.x;
        v1.y = v1_4.y;
        v1.z = v1_4.z;

        v2.x = v2_4.x;
        v2.y = v2_4.y;
        v2.z = v2_4.z;

        normal = cross(v1 - v0, v2 - v1); 
    }
    // TODO: Cal ampliar-lo per a acceptar Escalats
}
