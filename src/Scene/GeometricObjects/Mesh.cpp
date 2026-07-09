#include "GeometricObjects/Mesh.hpp"
#include <limits>

Mesh::Mesh(const string &fileName) : Object()
{
    nom = fileName;
    load(fileName);
}

Mesh::~Mesh()
{
    if (cares.size() > 0)
        cares.clear();
    if (vertexs.size() > 0)
        vertexs.clear();
}

void Mesh::makeTriangles()
{
    caresTriangles.clear();
for( const auto &face : cares){
    if(face.idxVertices.size() < 3) continue; // No es una cara válida
        int i0 = face.idxVertices[0];
        int i1 = face.idxVertices[1];
        int i2 = face.idxVertices[2];

        if (i0 < 0 || i1 < 0 || i2<0) continue; // Index no valids
        if(i0 >= (int)vertexs.size() || i1 >= (int)vertexs.size() || i2 >= (int)vertexs.size()) continue; // Index fora de rang

        vec3 v0(vertexs[i0]);
        vec3 v1(vertexs[i1]);
        vec3 v2(vertexs[i2]);
        Triangle t = Triangle(v0, v1, v2);
        t.setMaterial(material); // Assignar el material de la malla a cada triangle
        caresTriangles.push_back(t);
        
}
}

bool Mesh::hit(Ray &r, float tmin, float tmax, HitData &info) const
{
    if (hasBoundingSphere && !hitBoundingSphere(r, tmin, tmax)){
          return false; // Si la esfera de contenció no és intersecada, no cal comprovar les cares
    }

    // TO DO Fitxa 2: Cal implementar el mètode hit per a Mesh. El mètode ha de retornar cert si el raig intersecta la malla i fals en cas contrari. En cas d'intersecció, cal omplir el camp info amb la informació de la intersecció més propera al t_min del raig. La intersecció estarà entre t_min i t_max.
    bool hitAnything = false;
    float closestSoFar = tmax;

    for(const auto &tri: caresTriangles){
        HitData temp;
        if (tri.hit(r, tmin, closestSoFar, temp)) {
            hitAnything = true;
            closestSoFar = temp.t;
            info = temp;
            info.mat = material;
        }

       
    }
    if (!info.mat) return false; // or fallback material

    return hitAnything;
}

bool Mesh::hitAny(Ray &r, float tmin, float tmax) const
{
    // TO DO Fitxa 2: Cal implementar aquest metode per a Mesh. Es pot implementar de manera eficient sense calcular el punt d'interseccio, ni la normal, ni res més que no sigui necessari per retornar cert o fals depenent de si hi ha interseccio o no entre el raig i la malla entre tmin i tmax.
    
    for(const auto &tri: caresTriangles){
        if (tri.hitAny(r, tmin, tmax)) {
            return true;
        }
    }
    return false;
}

bool Mesh::allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const
{
    // TO DO Fitxa 3 / Fitxa 4
    return false;
}

void Mesh::aplicaTG(shared_ptr<TG> t)
{
}

void Mesh::update(int frame)
{
}

// Funció per eliminar espais al principi i final d'una cadena
void trim(std::string &str)
{
    size_t start = str.find_first_not_of(" \t\r\n");
    size_t end = str.find_last_not_of(" \t\r\n");
    str = (start == std::string::npos || end == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

// Funció per dividir una cadena en parts utilitzant espais com a separador
std::vector<std::string> split(const std::string &str)
{
    std::vector<std::string> tokens;
    std::istringstream stream(str);
    std::string token;
    while (stream >> token)
    {
        tokens.push_back(token);
    }
    return tokens;
}

// Funció per llegir el fitxer i processar el contingut
void Mesh::load(const std::string &fileName)
{
    std::ifstream file(fileName);
    if (!file)
    {
        std::cerr << "Boundary object file not found.\n";
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        trim(line);
        if (line.empty())
            continue;

        std::vector<std::string> lineParts = split(line);
        if (lineParts.empty())
            continue;

        // Si és un comentari
        if (lineParts[0] == "#")
        {
            // std::cout << "Comment: " << line.substr(1) << std::endl;
        }

        // Si és un vèrtex (v)
        else if (lineParts[0] == "v" && lineParts.size() >= 4)
        {
            vertexs.push_back(glm::vec4(
                std::stof(lineParts[1]),
                std::stof(lineParts[2]),
                std::stof(lineParts[3]),
                1.0f));
        }

        // Si és una normal (vn)
        else if (lineParts[0] == "vn")
        {
            // Placeholder per afegir normals si és necessari
        }

        // Si és una coordenada de textura (vt)
        else if (lineParts[0] == "vt")
        {
            // Placeholder per afegir textures si és necessari
        }

        // Si és una cara (f)
        else if (lineParts[0] == "f" && lineParts.size() >= 4)
        {
            Face face;
            for (size_t i = 1; i <= 3; ++i)
            { // Assumeix triangles
                size_t pos = lineParts[i].find('/');
                int idx = (pos != std::string::npos) ? std::stoi(lineParts[i].substr(0, pos)) - 1 : std::stoi(lineParts[i]) - 1;
                face.idxVertices.push_back(idx);
            }
            cares.push_back(face);
        }
    }
    makeTriangles();
    computeBoundingSphere(); // Calcular la esfera de contenció després de carregar la malla
    file.close();
}


void Mesh::computeBoundingSphere()
{
    if(!useBoundingSphere) return; // No fa falta calcular-la si no s'utilitzarà
    if (vertexs.empty())
    {
        hasBoundingSphere = false;
        return;
    }


    // Calcular una AABB i usar-ne el centre per ajustar millor l'esfera contenidora
    float maxFloat = std::numeric_limits<float>::max();
    vec3 minPoint(maxFloat);
    vec3 maxPoint(-maxFloat);
    for (const auto &v : vertexs)
    {
        vec3 p(v);
        minPoint = glm::min(minPoint, p);
        maxPoint = glm::max(maxPoint, p);
    }
    vec3 bsCenter = 0.5f * (minPoint + maxPoint);

    // Calcular el radi com la distància màxima des del centre a qualsevol vèrtex
    float bsRadius = 0.0f;
    for (const auto &v : vertexs)
    {
        float dist = length(vec3(v) - bsCenter);
        if (dist > bsRadius)
            bsRadius = dist;
    }

    boundingSphere = Sphere(bsCenter, bsRadius);
    hasBoundingSphere = true;
}


bool Mesh::hitBoundingSphere(Ray &r, float tmin, float tmax) const
{
    if(useBoundingSphere && hasBoundingSphere) {
        HitData tempInfo;
        return boundingSphere.hit(r, tmin, tmax, tempInfo);
    }
    return false;
}
