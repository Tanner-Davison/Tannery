#pragma once

#include "GraphicsContext.hpp"

// Reading rules for textures (filtering, wrapping). Holds no pixels; one Sampler can be
// shared by many Textures.
class Sampler {
  public:
    // Defaults suit textures: smooth and tiling. The shadow map uses NEAREST + CLAMP_TO_BORDER.
    explicit Sampler(const GraphicsContext& pContext,
                     VkFilter               pFilter      = VK_FILTER_LINEAR,
                     VkSamplerAddressMode   pAddressMode = VK_SAMPLER_ADDRESS_MODE_REPEAT);

    ~Sampler();
    // deleted copy and move
    Sampler(const Sampler&)            = delete;
    Sampler& operator=(const Sampler&) = delete;
    Sampler(Sampler&&)                 = delete;
    Sampler& operator=(Sampler&&)      = delete;

    VkSampler handle() const;

  private:
    VkDevice  device  = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE;
};
