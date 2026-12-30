#pragma once
#include "Vertex.hpp"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <vector>

struct MeshData {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    std::vector<std::byte> baseColorImage;  // a whole PNG/JPEG file; empty if model has none
};

MeshData loadModel(const std::filesystem::path& path);
