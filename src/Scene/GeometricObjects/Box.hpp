#pragma once
#include "Scene/GeometricObjects/Object.hpp"
#include "Utilities/TGs/TranslateTG.hpp"

class Box : public Object {
public:
    Box();
    Box(const vec3& minPoint, const vec3& maxPoint);
    virtual ~Box() {}

    bool hit(Ray &r, float tmin, float tmax, HitData &info) const override;
    bool hitAny(Ray &r, float tmin, float tmax) const override;
    bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const override;

    void update(int nframe) override;
    void aplicaTG(shared_ptr<TG> tg) override;

    vec3 getMin() const { return bmin; }
    vec3 getMax() const { return bmax; }

private:
    vec3 bmin;
    vec3 bmax;
};
