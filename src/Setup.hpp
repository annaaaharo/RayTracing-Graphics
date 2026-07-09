#pragma once

#include <memory>
#include <vector>

#include <glm/glm.hpp>

#include "Utilities/Image.hpp"
#include "Scene/Lights/Light.hpp"
#include "Scene/Lights/PointLight.hpp"
#include "Renders/Integrators/IntegratorSetup.hpp"
#include "Scene/Camera.hpp"

using namespace glm;
using namespace std;

class Setup
{
public:
    int viewportWidth;
    int viewportHeight;

    shared_ptr<Camera> camera;

    vec3 globalAmbientLight;
    int maxLights; // Maximum number of lights allowed
    vector<PointLight> lights;

    int numSpheres;

    std::string selectedIntegrator; // "PATHTRACING", "RAYTRACING", "RAYCASTING", "RAYMARCHING"
    shared_ptr<IntegratorSetup> integratorSetup;

    Setup(int ww, int wh)
    {
        viewportWidth = ww;
        viewportHeight = wh;

        // Camera settings
        camera = make_shared<Camera>(vec3(0.0f, 3.0f, 5.0f),
                                     vec3(0.0f, 0.0f, 0.0f),
                                     vec3(0.0f, 1.0f, 0.0f),
                                     90.0f);

        // Light settings
        globalAmbientLight = vec3(0.5f, 0.5f, 0.5f);
        maxLights = 8; // Allow up to 8 lights

        // Add default light
        lights.clear();
        lights.push_back(PointLight(
            vec3(2.0f, 8.0f, 1.0f),   // posició
            vec3(0.1f, 0.1f, 0.1f),   // Ia
            vec3(0.7f, 0.7f, 0.7f),   // Id
            vec3(1.0f, 1.0f, 1.0f),   // Is
            1.0f, 0.0f, 0.001f         // atenuació
        ));

        numSpheres = 3;

        selectedIntegrator = "RAYTRACING";
        integratorSetup = make_shared<IntegratorSetup>();
    }

    ~Setup() {}

    Setup &operator=(const Setup &other)
    {
        if (this != &other)
        { // Evitar autoassignació
            viewportWidth = other.viewportWidth;
            viewportHeight = other.viewportHeight;

            // Camera settings
            camera = other.camera;

            // Light settings
            globalAmbientLight = other.globalAmbientLight;
            maxLights = other.maxLights;
            lights = other.lights;

            numSpheres = other.numSpheres;

            selectedIntegrator = other.selectedIntegrator;
            integratorSetup = other.integratorSetup;
        }
        return *this; // Retornem *this per permetre assignacions encadenades
    }
    
    // Add  methods for light management
    void addLight()
    {
        if (lights.size() < static_cast<size_t>(maxLights))
        {
            lights.push_back(PointLight());
        }
    }

    void removeLight(int index)
    {
        if (index >= 0 && index < static_cast<int>(lights.size()) && lights.size() > 1)
        {
            lights.erase(lights.begin() + index);
        }
    }
};
