
#pragma once
#include "MaterialDescriptors.hpp"
#include "Mesh.hpp"
#include "ModelLoader.hpp"
#include "Texture.hpp"

#include <filesystem>

// Everything one loaded model owns: its shape and its surface
class Model {
public:
    Model(const GraphicsContext& context,
          const Sampler& sampler,
          const std::filesystem::path& path);

    const Mesh& getMesh() const { return mesh; }

    const MaterialDescriptors& getMaterial() const { return material; }

private:
    Model(const GraphicsContext& context, const Sampler& sampler, const MeshData& data);

    Mesh mesh;
    Texture texture;  // before material, which points at it
    MaterialDescriptors material;
};
