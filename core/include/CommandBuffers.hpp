#pragma once
#include "Profiling.hpp"
#include "queueFamilies.hpp"
#include "RenderObject.hpp"

#include <vulkan/vulkan.h>

#include <span>
#include <vector>

// What the sun's pass needs. Borrowed from Renderer, which owns and destroys the real objects.
struct ShadowPass {
    VkImage image                   = VK_NULL_HANDLE;  // for the barriers
    VkImageView view                = VK_NULL_HANDLE;  // what we draw into
    VkExtent2D extent               = {};              // size of the shadow map
    VkPipeline pipeline             = VK_NULL_HANDLE;  // the depth-only recipe
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;  // for set 0 and the model matrix
};

class CommandBuffers {
public:
    // pProfileCtx: from GpuProfiler (nullptr when profiling is compiled out); must outlive this
    CommandBuffers(VkDevice pDevice,
                   const QueueFamilyIndices& indices,
                   uint32_t frameCount,
                   TracyVkCtx pProfileCtx);
    ~CommandBuffers();

    // copy and move destruction
    CommandBuffers(const CommandBuffers&)            = delete;
    CommandBuffers& operator=(const CommandBuffers&) = delete;
    CommandBuffers(CommandBuffers&&)                 = delete;
    CommandBuffers& operator=(CommandBuffers&&)      = delete;

    VkCommandBuffer record(uint32_t frameIndex,
                           VkImage image,
                           VkImageView imageView,
                           VkImageView pDepthImageView,
                           VkImage pDepthImage,
                           VkExtent2D extent,
                           VkPipeline pipeline,
                           VkPipelineLayout pipelineLayout,
                           VkDescriptorSet frameSet,     // set 0: camera
                           VkDescriptorSet materialSet,  // set 1: texture + sampler
                           const ShadowPass& shadow,     // the sun's pass, drawn first
                           std::span<const RenderObject> objects);

private:
    std::vector<VkCommandBuffer> commandBuffers;
    VkCommandPool commandPool = VK_NULL_HANDLE;
    VkDevice device           = VK_NULL_HANDLE;
    TracyVkCtx profileCtx     = nullptr;  // borrowed: GPU zone timestamps
};
