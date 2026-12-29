#pragma once
#include <glm/glm.hpp>

// Must match the 'CameraUBO' block in triangle.vert (std140: 2 mat4s, 16-byte aligned)
struct CameraUBO {
    glm::mat4 view;  //64 bytes
    glm::mat4 proj;  // 64 bytes
};  // total: 128 bytes

// 128 bytes (glm::mat4 = 16 floats and 1 float = 4 bytes 16 x 4 = 64; 64x2 = 128)
