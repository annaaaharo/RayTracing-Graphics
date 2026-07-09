#include "Renderer.hpp"
#include <vector>
#include <algorithm>
#include <limits>
#include <glm/gtc/random.hpp>

void Renderer::render(const std::shared_ptr<Scene> scene, shared_ptr<IntegratorSetup> config, int w, int h, Image &fb)
{
    fb.resize(w, h);
    float scale = tan(glm::radians(scene->camera->fov) / 2.0f);
    float aspectRatio = static_cast<float>(w) / h;

    // Calcula el vector de direccio des de la camera al VRP i la resta d'eixos de la camera
    glm::vec3 cameraDirection = glm::normalize(scene->camera->position - scene->camera->vrp);
    glm::vec3 cameraRight = glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), cameraDirection));
    glm::vec3 cameraUp = glm::cross(cameraDirection, cameraRight);

    std::vector<glm::vec3> pixels(w * h);
    int raysPerPixel = std::max(1, config->raysPerPixel);

    for (int y = 0; y < h; y++)
    {
        std::cout << "\r [ " << (int)(100 * (y + 1) / h) << "% ] Rendering in progress " << std::flush;

        for (int x = 0; x < w; x++)
        {
            glm::vec3 pixelColor(0.0f);

            for (int sample = 0; sample < raysPerPixel; sample++)
            {
                float sampleOffsetX = raysPerPixel == 1 ? 0.5f : glm::linearRand(0.0f, 1.0f);
                float sampleOffsetY = raysPerPixel == 1 ? 0.5f : glm::linearRand(0.0f, 1.0f);

                // Mostreja dins del pixel per suavitzar les vores
                float u = (2.0f * (x + sampleOffsetX)) / w - 1.0f;
                float v = 1.0f - (2.0f * (y + sampleOffsetY)) / h;

                u = u * scale * aspectRatio;
                v = v * scale;

                glm::vec3 rayDirection = glm::normalize(-cameraDirection + u * cameraRight + v * cameraUp);
                Ray ray(scene->camera->position, rayDirection);

                pixelColor += integrator->trace(ray, scene, config);
            }

            pixels[y * w + x] = pixelColor / static_cast<float>(raysPerPixel);
        }
    }

    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            fb.setPixelColor(x, y, pixels[y * w + x]);
        }
    }
}
