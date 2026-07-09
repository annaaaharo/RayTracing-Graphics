#include "Shaders/ShaderFactory.hpp"

shared_ptr<Shader> ShaderFactory::createShader(SHADER_TYPES t)
{
    shared_ptr<Shader> s;
    switch (t)
    {
    case COLOR:
        s = make_shared<ColorShader>();
        break;
    case NORMAL:
        s = make_shared<NormalShading>();
        break;
    case DIFFUSE:
        s = make_shared<DiffuseShader>();
        break;
    case BLINNPHONG:
        s = make_shared<BlinnPhongShader>();
        break;
    default:
        break;
    }
    return s;
}

shared_ptr<Shader> ShaderFactory::createShader(vec3 ka, vec3 kd, vec3 ks, float shininess, SHADER_TYPES t)
{
    shared_ptr<Shader> s;
    switch (t)
    {
    case COLOR:
        s = make_shared<ColorShader>(kd);
        break;
    case NORMAL:
        s = make_shared<NormalShading>(ka);
        break;
    case DIFFUSE:
        s = make_shared<DiffuseShader>(kd);
        break;
    case BLINNPHONG:
        s = make_shared<BlinnPhongShader>(kd, ks, shininess);
        break;
    default:
        break;
    }
    return s;
}

ShaderFactory::SHADER_TYPES ShaderFactory::getIndexType(shared_ptr<Shader> s)
{
    if (dynamic_pointer_cast<ColorShader>(s) != nullptr)
    {
        return SHADER_TYPES::COLOR;
    }
    if (dynamic_pointer_cast<NormalShading>(s) != nullptr)
    {
        return SHADER_TYPES::NORMAL;
    }
    if (dynamic_pointer_cast<DiffuseShader>(s) != nullptr)
    {
        return SHADER_TYPES::DIFFUSE;
    }
    
    return SHADER_TYPES::COLOR;
}

ShaderFactory::SHADER_TYPES ShaderFactory::getIndexType(const std::string &s)
{
    if (s == "NORMAL")
    {
        return SHADER_TYPES::NORMAL;
    }
    if (s == "COLOR")
    {
        return SHADER_TYPES::COLOR;
    }
    if (s == "DIFFUSE")
    {
        return SHADER_TYPES::DIFFUSE;
    }
    if (s == "DEPTH")
    {
        return SHADER_TYPES::DEPTH;
    }
    if (s == "TOON")
    {
        return SHADER_TYPES::TOON;
    }
    if (s == "GOURAUD")
    {
        return SHADER_TYPES::GOURAUD;
    }
    if (s == "PHONG")
    {
        return SHADER_TYPES::PHONG;
    }
    if (s == "BLINNPHONG")
    {
        return SHADER_TYPES::BLINNPHONG;
    }
    return SHADER_TYPES::NORMAL;
}