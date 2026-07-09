#include "Materials/MaterialFactory.hpp"
#include "Shaders/ColorShader.hpp"

shared_ptr<Material> MaterialFactory::createMaterial(MATERIAL_TYPES t)
{
    shared_ptr<Material> m;
    shared_ptr<Shader> shader = std::make_shared<ColorShader>(vec3(1.0f, 1.0f, 1.0f));

    switch (t)
    {
    case LAMBERTIAN:
        m = make_shared<Lambertian>();
        m->setShader(shader);
        break;
    case TRANSPARENT:
        m = make_shared<Transparent>();
        m->setShader(shader);
        break;
    case METAL:
        m = make_shared<Metal>();
        m->setShader(shader);
        break;
    default:
        break;
    }
    return m;
}

shared_ptr<Material> MaterialFactory::createMaterial(vec3 a, vec3 d, vec3 s, float beta, float opacity, MATERIAL_TYPES t)
{
    shared_ptr<Material> m;
    shared_ptr<Shader> shader = std::make_shared<ColorShader>(d);
    switch (t)
    {
    case LAMBERTIAN:
        m = make_shared<Lambertian>(a, d, s, beta);
        m->setShader(shader);
        break;
    case METAL:
        m = make_shared<Metal>(a, d, s, beta);
        m->setShader(shader);
        break;
    case TRANSPARENT:
        m = make_shared<Transparent>(a, d, s, beta, vec3(0.8f), opacity, 1.5f);
        m->setShader(shader);
        break;
    default:
        // TO DO Fitxa 2-3: Cal implementar la creació de material a partir dels paràmetres per a cada tipus de material.
        break;
    }
    return m;
}

shared_ptr<Material> MaterialFactory::createMaterial(const nlohmann::json &j, MATERIAL_TYPES t)
{
    shared_ptr<Material> m;
    shared_ptr<Shader> shader = std::make_shared<ColorShader>(vec3(1.0f, 1.0f, 1.0f));
    switch (t)
    {
    case LAMBERTIAN:
    {
        if (!j.contains("ka") ||
            !j.contains("kd") ||
            !j.contains("ks") ||
            !j.contains("shininess") ||

            !j["ka"].is_array() ||
            j["ka"].size() != 3 ||

            !j["kd"].is_array() ||
            j["kd"].size() != 3 ||

            !j["ks"].is_array() ||
            j["ks"].size() != 3 ||

            !j["shininess"].is_number())
        {
            throw std::invalid_argument("JSON object does not contain valid fields for Lambertian material");
        }

        vec3 ka(
            j["ka"][0].get<float>(),
            j["ka"][1].get<float>(),
            j["ka"][2].get<float>());

        vec3 kd(
            j["kd"][0].get<float>(),
            j["kd"][1].get<float>(),
            j["kd"][2].get<float>());

        vec3 ks(
            j["ks"][0].get<float>(),
            j["ks"][1].get<float>(),
            j["ks"][2].get<float>());

        float sh = j["shininess"].get<float>();

        m = make_shared<Lambertian>(ka, kd, ks, sh);
        break;
    }
    case MATERIALTEXTURA:
    {
        // read the field file which is a string
        if (!j.contains("file") || !j["file"].is_string())
        {
            throw std::invalid_argument("JSON object does not contain valid field 'file' for MaterialTextura material");
        }
 
        std::filesystem::path path(j["file"].get<std::string>());
        // Only if the path is relative
        if (path.is_relative())
        {
            path = (std::filesystem::path(RESOURCES_DIR) / path).lexically_normal();
            // std::cout << "path texture: " << path.string() << std::endl; // DEBUG
        }
        std::string utf8 = path.string();
        const char* filepath = utf8.c_str();

        // TODO Fitxa 2: Cal implementar la creació de material a partir d'un objecte JSON per al tipus MATERIALTEXTURA. 
        // El nom complet del fitxer de la textura està a la variable filepath. 


        break;
    }
    case METAL:
    {
        if (!j.contains("ka") ||
            !j.contains("kd") ||
            !j.contains("ks") ||
            !j.contains("shininess") ||

            !j["ka"].is_array() ||
            j["ka"].size() != 3 ||

            !j["kd"].is_array() ||
            j["kd"].size() != 3 ||

            !j["ks"].is_array() ||
            j["ks"].size() != 3 ||

            !j["shininess"].is_number())
        {
            throw std::invalid_argument("JSON object does not contain valid fields for Metal material");
        }

        vec3 ka(
            j["ka"][0].get<float>(),
            j["ka"][1].get<float>(),
            j["ka"][2].get<float>());

        vec3 kd(
            j["kd"][0].get<float>(),
            j["kd"][1].get<float>(),
            j["kd"][2].get<float>());

        vec3 ks(
            j["ks"][0].get<float>(),
            j["ks"][1].get<float>(),
            j["ks"][2].get<float>());

        float sh = j["shininess"].get<float>();

        m = make_shared<Metal>(ka, kd, ks, sh);
        break;
    }
    case TRANSPARENT:
{
    
    if (!j.contains("ka") || !j["ka"].is_array() || j["ka"].size() != 3 ||
        !j.contains("kd") || !j["kd"].is_array() || j["kd"].size() != 3 ||
        !j.contains("ks") || !j["ks"].is_array() || j["ks"].size() != 3 ||
        !j.contains("kt") || !j["kt"].is_array() || j["kt"].size() != 3 ||
        !j.contains("shininess") || !j["shininess"].is_number())
    {
        throw std::invalid_argument("JSON object does not contain valid fields for Transparent material");
    }

    // accepta diversos noms per compatibilitat amb escenes
    float nu_t = 1.5f;
    float dmax = 1.5f; // valor per defecte de dmax
    if (j.contains("refractive_index") && j["refractive_index"].is_number())
        nu_t = j["refractive_index"].get<float>();
    else if (j.contains("nu_t") && j["nu_t"].is_number())
        nu_t = j["nu_t"].get<float>();
    else if (j.contains("nut") && j["nut"].is_number())
        nu_t = j["nut"].get<float>();
    
    if (j.contains("dmax") && j["dmax"].is_number())
        dmax = j["dmax"].get<float>();
    
    vec3 ka(j["ka"][0].get<float>(), j["ka"][1].get<float>(), j["ka"][2].get<float>());
    vec3 kd(j["kd"][0].get<float>(), j["kd"][1].get<float>(), j["kd"][2].get<float>());
    vec3 ks(j["ks"][0].get<float>(), j["ks"][1].get<float>(), j["ks"][2].get<float>());
    vec3 kt(j["kt"][0].get<float>(), j["kt"][1].get<float>(), j["kt"][2].get<float>());
    float sh = j["shininess"].get<float>();

    m = make_shared<Transparent>(ka, kd, ks, sh, kt, nu_t, dmax);
    break;
}

 
    default:
        break;
    }
    return m;
}

MaterialFactory::MATERIAL_TYPES MaterialFactory::getIndexType(shared_ptr<Material> o)
{
    if (dynamic_pointer_cast<Lambertian>(o) != nullptr)
    {
        return MATERIAL_TYPES::LAMBERTIAN;
    } if (dynamic_pointer_cast<Metal>(o) != nullptr)
    {
        return MATERIAL_TYPES::METAL;
    }
    if (dynamic_pointer_cast<Transparent>(o) != nullptr)
    {
        return MATERIAL_TYPES::TRANSPARENT;
    }
    if (dynamic_pointer_cast<Transparent>(o) != nullptr)
    {
        return MATERIAL_TYPES::TRANSPARENT;
    }
    return MATERIAL_TYPES::LAMBERTIAN;
}

MaterialFactory::MATERIAL_TYPES MaterialFactory::getIndexType(const std::string &s)
{
    if (s == "LAMBERTIAN")
    {
        return MATERIAL_TYPES::LAMBERTIAN;
    }
    if (s == "METAL")
    {
        return MATERIAL_TYPES::METAL;
    }
    if (s == "TRANSPARENT")
    {
        return MATERIAL_TYPES::TRANSPARENT;
    }
    if (s == "MATERIALTEXTURA")
    {
        return MATERIAL_TYPES::MATERIALTEXTURA;
    }
    return MATERIAL_TYPES::LAMBERTIAN;
}
