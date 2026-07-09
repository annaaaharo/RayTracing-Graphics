#include "Box.hpp"
#include <cfloat>
#include <algorithm>

Box::Box() : bmin(vec3(-0.5f)), bmax(vec3(0.5f)) {}
Box::Box(const vec3& minPoint, const vec3& maxPoint) : bmin(minPoint), bmax(maxPoint) {}

bool Box::hit(Ray &r, float tmin, float tmax, HitData &info) const
{
    float t0 = tmin;
    float t1 = tmax;

    for (int a = 0; a < 3; ++a) {
        const float epsDir = 1e-8f;
        if (fabs(r.direction[a]) < epsDir){
            //si el raig és paral·lel a les cares del cub, cal comprovar si el punt d'origen del raig està dins del rang de les altres dues dimensions
            if (r.origin[a] < bmin[a] - epsDir || r.origin[a] > bmax[a] + epsDir) return false; // El raig no intersecta el cub
            continue;
        }
        float invD = 1.0f / r.direction[a];
        float tNear = (bmin[a] - r.origin[a]) * invD;
        float tFar  = (bmax[a] - r.origin[a]) * invD;

        if (invD < 0.0f) std::swap(tNear, tFar);

        t0 = std::max(t0, tNear);
        t1 = std::min(t1, tFar);

        if (t1 < t0) return false;
    }

    info.t = t0;
    info.p = r(info.t);
    info.mat = material;

    const float eps = 1e-4f;
    if (fabs(info.p.x - bmin.x) < eps) info.normal = vec3(-1,0,0);
    else if (fabs(info.p.x - bmax.x) < eps) info.normal = vec3(1,0,0);
    else if (fabs(info.p.y - bmin.y) < eps) info.normal = vec3(0,-1,0);
    else if (fabs(info.p.y - bmax.y) < eps) info.normal = vec3(0,1,0);
    else if (fabs(info.p.z - bmin.z) < eps) info.normal = vec3(0,0,-1);
    else info.normal = vec3(0,0,1);

    return true;
}

bool Box::hitAny(Ray &r, float tmin, float tmax) const {
    HitData dummy;
    return hit(r, tmin, tmax, dummy);
}
bool Box::allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const {
    HitData h;
    if (!hit(r, tmin, tmax, h)) return false;
    listHitDatas.push_back(h);
    return true;
}
void Box::update(int) {}
void Box::aplicaTG(shared_ptr<TG> tg) {
    if (dynamic_pointer_cast<TranslateTG>(tg)) {
        vec4 mn(bmin, 1.0f), mx(bmax, 1.0f);
        mn = tg->getTG() * mn;
        mx = tg->getTG() * mx;
        bmin = vec3(mn);
        bmax = vec3(mx);
    }
}
