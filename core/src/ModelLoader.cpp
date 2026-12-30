#include "ModelLoader.hpp"

#include <fastgltf/core.hpp>
#include <fastgltf/glm_element_traits.hpp>
#include <fastgltf/tools.hpp>

#include <cstddef>
#include <format>
#include <stdexcept>
#include <variant>

MeshData loadModel(const std::filesystem::path& path) {
    // 1. Read the file's bytes
    auto file = fastgltf::GltfDataBuffer::FromPath(path);
    // error Check__
    if (file.error() != fastgltf::Error::None) {
        throw std::runtime_error(std::format("Could not open model {}: {}",
                                             path.string(),
                                             fastgltf::getErrorMessage(file.error())));
    }

    // 2. Parse the bytes into an asset
    fastgltf::Parser parser;
    auto asset =
        parser.loadGltf(file.get(), path.parent_path(), fastgltf::Options::LoadExternalBuffers);
    // error Check__
    if (asset.error() != fastgltf::Error::None) {
        throw std::runtime_error(std::format("Failed to Parse the bytes into an Asset: {}: {}",
                                             path.string(),
                                             fastgltf::getErrorMessage(asset.error())));
    }
    // 3. First drawable piece of the first mesh
    if (asset->meshes.empty() || asset->meshes[0].primitives.empty()) {
        throw std::runtime_error(std::format("Model {} has no mesh", path.string()));
    }
    const auto& primitive = asset->meshes[0].primitives[0];
    if (!primitive.indicesAccessor.has_value()) {
        throw std::runtime_error(std::format("Model {} has no indices", path.string()));
    }
    MeshData data;

    // 4. Indices
    const auto& indexAccessor = asset->accessors[*primitive.indicesAccessor];
    data.indices.reserve(indexAccessor.count);
    fastgltf::iterateAccessor<uint32_t>(asset.get(), indexAccessor, [&](uint32_t index) {
        data.indices.push_back(index);
    });

    // 5. Positions: every mesh must have them
    const auto position = primitive.findAttribute("POSITION");
    if (position == primitive.attributes.end()) {
        throw std::runtime_error(std::format("Model {} has no positions", path.string()));
    }
    const auto& positionAccessor = asset->accessors[position->accessorIndex];
    data.vertices.resize(positionAccessor.count);
    fastgltf::iterateAccessorWithIndex<glm::vec3>(
        asset.get(),
        positionAccessor,
        [&](glm::vec3 value, std::size_t i) {
            data.vertices[i].pos   = value;
            data.vertices[i].color = glm::vec3(1.0f);  // the file has no colors, so use white
        });

    // 6. UVs: optional, so a model without them just keeps (0, 0) everywhere
    // TEXCOORD_0 is glTF's name for the first set of UV's
    const auto uv = primitive.findAttribute("TEXCOORD_0");
    if (uv != primitive.attributes.end()) {
        const auto& uvAccessor = asset->accessors[uv->accessorIndex];
        // No resize: the vertices already exist, this only fills in one more field
        fastgltf::iterateAccessorWithIndex<glm::vec2>(asset.get(),
                                                      uvAccessor,
                                                      [&](glm::vec2 value, std::size_t i) {
                                                          data.vertices[i].uv = value;
                                                      });
    }
    // 7. Normals:
    const auto normal = primitive.findAttribute("NORMAL");
    if (normal != primitive.attributes.end()) {
        const auto& normalAccessor = asset->accessors[normal->accessorIndex];
        // No resize: the vertices already exist, this only fills in one more field
        fastgltf::iterateAccessorWithIndex<glm::vec3>(asset.get(),
                                                      normalAccessor,
                                                      [&](glm::vec3 value, std::size_t i) {
                                                          data.vertices[i].normal = value;
                                                      });
    }

    // 8. Base color image: optional, still compressed (PNG/JPEG)
    if (primitive.materialIndex.has_value()) {
        const auto& material = asset->materials[*primitive.materialIndex];
        if (material.pbrData.baseColorTexture.has_value()) {
            const auto& texture = asset->textures[material.pbrData.baseColorTexture->textureIndex];
            const auto& image   = asset->images[*texture.imageIndex];
            // Only images packed inside the file (.glb) are supported for now
            if (const auto* view = std::get_if<fastgltf::sources::BufferView>(&image.data)) {
                const auto bytes =
                    fastgltf::DefaultBufferDataAdapter{}(asset.get(), view->bufferViewIndex);
                data.baseColorImage.assign(bytes.begin(), bytes.end());
            }
        }
    }
    return data;
}
