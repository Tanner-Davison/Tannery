#include "Model.hpp"

// Read the file once, then let the private constructor use the data twice (mesh + texture)
Model::Model(const GraphicsContext& context,
             const Sampler& sampler,
             const std::filesystem::path& path)
    : Model(context, sampler, loadModel(path)) {}

Model::Model(const GraphicsContext& context, const Sampler& sampler, const MeshData& data)
    : mesh(context, data)
    , texture(context, data.baseColorImage)
    , material(context, texture, sampler) {}
