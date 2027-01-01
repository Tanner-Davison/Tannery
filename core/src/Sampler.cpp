#include "Sampler.hpp"

#include "vk_enum_string_helper.h"

#include <format>
#include <stdexcept>

Sampler::Sampler(const GraphicsContext& pContext,
                 VkFilter pFilter,
                 VkSamplerAddressMode pAddressMode)
    : device(pContext.deviceHandle()) {
    VkSamplerCreateInfo samplerInfo{};
    samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    // Filtering: LINEAR blends the 4 nearest pixels (smooth), NEAREST reads exactly one
    samplerInfo.magFilter = pFilter;
    samplerInfo.minFilter = pFilter;

    // UVs outside 0..1: REPEAT tiles the image, CLAMP_TO_BORDER returns borderColor
    samplerInfo.addressModeU = pAddressMode;
    samplerInfo.addressModeV = pAddressMode;
    samplerInfo.addressModeW = pAddressMode;  // 3D textures only, set for safety

    // Anisotropy: off until the samplerAnisotropy device feature is enabled
    samplerInfo.anisotropyEnable = VK_FALSE;
    samplerInfo.maxAnisotropy    = 1.0f;

    // Mips: LINEAR blends between two levels (trilinear). The sampler is shared by many
    // textures with different level counts, so don't cap maxLod: CLAMP_NONE lets the
    // image's own level count be the limit.
    samplerInfo.mipmapMode = pFilter == VK_FILTER_LINEAR ? VK_SAMPLER_MIPMAP_MODE_LINEAR
                                                         : VK_SAMPLER_MIPMAP_MODE_NEAREST;
    samplerInfo.mipLodBias = 0.0f;
    samplerInfo.minLod     = 0.0f;
    samplerInfo.maxLod     = VK_LOD_CLAMP_NONE;

    // CLAMP_TO_BORDER only. White is 1.0: in the shadow map, the farthest distance = never shadowed
    samplerInfo.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE;

    // Unused; values match the {} zero-init, written out to be explicit
    samplerInfo.compareEnable           = VK_FALSE;  // for shadow-map depth compares
    samplerInfo.compareOp               = VK_COMPARE_OP_ALWAYS;
    samplerInfo.unnormalizedCoordinates = VK_FALSE;  // UVs are 0..1, not pixel indices

    VkResult res = vkCreateSampler(device, &samplerInfo, nullptr, &sampler);
    if (res != VK_SUCCESS) {
        throw std::runtime_error(
            std::format("Failed to create sampler. VkError: {}", string_VkResult(res)));
    }
}

Sampler::~Sampler() {
    vkDestroySampler(device, sampler, nullptr);
}

VkSampler Sampler::handle() const {
    return sampler;
}
