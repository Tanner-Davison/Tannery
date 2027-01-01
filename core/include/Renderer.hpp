#pragma once
#include "CommandBuffers.hpp"
#include "DepthImage.hpp"
#include "FrameDescriptors.hpp"
#include "GpuProfiler.hpp"
#include "GraphicsContext.hpp"
#include "MaterialDescriptors.hpp"
#include "Pipeline.hpp"
#include "RenderObject.hpp"
#include "Sampler.hpp"
#include "Swapchain.hpp"
#include "swapchainSupport.hpp"
#include "SyncObjects.hpp"
#include "UniformData.hpp"
#include "Window.hpp"

#include <memory>
#include <span>

class Renderer {
public:
    Renderer(const GraphicsContext& context,
             const Window& window,
             const MaterialDescriptors& material);
    ~Renderer() = default;

    Renderer(const Renderer&)            = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&)                 = delete;
    Renderer& operator=(Renderer&&)      = delete;

    void drawFrame(const CameraUBO& camera, std::span<const RenderObject> objects);
    void onFramebufferResized();
    float aspectRatio() const;

private:
    static SwapchainSupport pickSwapchainSupport(VkPhysicalDevice pPhysicalDevice,
                                                 VkSurfaceKHR pSurface);
    void recreateSwapchain();

    // Borrowed, ownded by App (declared before the Renderer there, so they outlive it)
    const GraphicsContext& context;
    GLFWwindow* window;
    const MaterialDescriptors& material;

    bool framebufferResized = false;
    uint32_t currentFrame   = 0;

    // Rebuilt on resize
    SwapchainSupport support;

    std::unique_ptr<Swapchain> swapchain;
    std::unique_ptr<SyncObjects> syncObjects;  // render-complete semaphores follow the image count
    std::unique_ptr<DepthImage> depthImage;

    // Live for the whole program ( Nothing here depends on the window size )
    static constexpr uint32_t SHADOW_MAP_SIZE = 2048;  // pixels per side; bigger = sharper shadows
    DepthImage shadowMap;  // distances from the sun, sampled by triangle.frag
    Sampler shadowSampler;  // one exact distance; outside the map = 1.0 (lit)

    FrameDescriptors descriptors;
    Pipeline pipeline;
    Pipeline shadowPipeline;  // depth only drawn from sun
    GpuProfiler
        gpuProfiler;  // GPU timestamp context; declared before commandBuffers, which borrow it
    CommandBuffers commandBuffers;
};
