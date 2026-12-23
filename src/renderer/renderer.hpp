#pragma once

#include <cstdint>
#include <vector>

#include <vulkan/vulkan_raii.hpp>

#include "frameContext.hpp"
#include "renderTarget.hpp"
#include "swapChain.hpp"
#include "passes/scenePass.hpp"
#include "pipeline/descriptor.hpp"
#include "pipeline/graphicsPipeline.hpp"
#include "resources/resourceUploader.hpp"
#include "resources/texture.hpp"
#include "scene/mesh.hpp"
#include "scene/model.hpp"

class Window;
class VulkanContext;

class Renderer {
    public:
        void initialize(VulkanContext& vulkanContext, Window& window);
        void drawFrame();

    private:
        void createCommandPool();
        void createUniformBuffers();
        void createCommandBuffers();
        void createSyncObjects();
        void updateUniformBuffer(uint32_t currentImage);
        void recreateSwapChain();

    private:
        Window*         window        = nullptr;
        VulkanContext*  vulkanContext = nullptr;

        vk::raii::CommandPool            commandPool = nullptr;
        ResourceUploader                 resourceUploader;
        SwapChain                        swapChain;
        RenderTarget                     renderTarget;

        Texture                          texture;
        Model                            model;
        Mesh                             mesh;
        std::vector<FrameContext>        frames;
        std::vector<vk::raii::Semaphore> renderFinishedSemaphores;

        Descriptor                       descriptor;
        GraphicsPipeline                 graphicsPipeline;
        ScenePass                        scenePass;
        uint32_t                         frameIndex = 0;
};
