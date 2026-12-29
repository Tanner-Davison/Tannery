
#pragma once
#include <glm/glm.hpp>

struct ObjectPushConstants {
    glm::mat4 model;
};

// 64 bytes (glm::mat4 = 16 floats and 1 float is 4 bytes 16 x 4 = 64);
