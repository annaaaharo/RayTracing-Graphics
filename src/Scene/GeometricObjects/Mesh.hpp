#pragma once

#include <vector>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <glm/glm.hpp>

#include "Scene/GeometricObjects/Object.hpp"
#include "GeometricObjects/Face.hpp"
#include "GeometricObjects/Sphere.hpp"
#include "GeometricObjects/Triangle.hpp"

using namespace std;

class Mesh : public Object
{
public:
    Mesh() {};
    Mesh(const string &fileName);

    virtual bool hit(Ray &r, float tmin, float tmax, HitData &info) const override;
    virtual bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const override;
    virtual bool hitAny(Ray &r, float tmin, float tmax) const override;

    virtual void update(int nframe) override;
    virtual void aplicaTG(shared_ptr<TG> tg) override;


    void computeBoundingSphere();
    bool hitBoundingSphere(Ray &r, float tmin, float tmax) const;

    virtual ~Mesh();

private:
    string nom;           // nom del fitxer
    vector<Face> cares;   // facees o cares de l'objecte
    vector<vec4> vertexs; // vertexs de l'objecte sense repetits

    Sphere boundingSphere; // Esfera de contenció per a la malla
    bool hasBoundingSphere = false;
    bool useBoundingSphere = true;

    void load(const std::string &filename);
    void makeTriangles();

    vector<Triangle> caresTriangles; // Triangles generats a partir de les cares per facilitar la intersecció
};
