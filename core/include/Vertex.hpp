#pragma once

#include <glm/glm.hpp>
#include <vulkan/vulkan.h>

#include <array>

// Vertex.hpp describes how the pipeline reads vertices
struct Vertex {
    glm::vec3 pos;     // Where it is
    glm::vec3 color;   // What color it is
    glm::vec2 uv;      // texture coordinate: (0,0) top-left of the image, (1,1) bottom-right
    glm::vec3 normal;  // which way the surface faces; always 1 long

    static VkVertexInputBindingDescription getBindingDescription() {
        VkVertexInputBindingDescription binding{};
        binding.binding   = 0;
        binding.stride    = sizeof(Vertex);
        binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        return binding;
    }

    // VK_FORMAT_R32G32B32_SFLOAT: x3 32 bit float
    // VK_FORMAT_R32G32_SFLOAT: x2 32 bit float
    static std::array<VkVertexInputAttributeDescription, 4> getAttributeDescription() {
        std::array<VkVertexInputAttributeDescription, 4> attrs{};
        // atts {location, binding, format,  offset}
        attrs[0] = {0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, pos)};
        attrs[1] = {1, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, color)};
        attrs[2] = {2, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, uv)};
        attrs[3] = {3, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, normal)};
        return attrs;
    }

    //attrs[2] = {2, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, uv)};
    //            |  |   |                        |
    //            |  |   |                        +-- offset: where `uv` starts inside one Vertex (bytes)
    //            |  |   +-- format: what the bytes ARE
    //            |  +-- binding: which vertex buffer (we only have buffer 0 so far)
    //            +-- location: which shader input this feeds
};
