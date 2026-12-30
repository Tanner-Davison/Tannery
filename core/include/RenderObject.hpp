#pragma once
#include "MaterialDescriptors.hpp"
#include "Mesh.hpp"

#include <glm/glm.hpp>

// One thing to draw, what shape it is & where it is
struct RenderObject {
    const Mesh* mesh                    = nullptr;
    const MaterialDescriptors* material = nullptr;
    glm::mat4 model                     = glm::mat4(1.0f);
};
