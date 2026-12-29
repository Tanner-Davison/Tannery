#pragma once
#include "Vertex.hpp"

#include <cstdint>
#include <filesystem>
#include <vector>

struct MeshData {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
};

MeshData loadModel(const std::filesystem::path& path);
