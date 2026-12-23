#pragma once

#include <cstdint>

#include <vulkan/vulkan_raii.hpp>

class SwapChain;
class RenderTarget;
class GraphicsPipeline;
class Descriptor;
class Mesh;

class ScenePass {
    public:
        void initialize(SwapChain& swapChain,
                        RenderTarget& renderTarget,
                        GraphicsPipeline& graphicsPipeline,
                        Descriptor& descriptor,
                        Mesh& mesh);
        void record(vk::raii::CommandBuffer& commandBuffer, uint32_t imageIndex, uint32_t frameIndex);

    private:
        SwapChain*        swapChain        = nullptr;
        RenderTarget*     renderTarget     = nullptr;
        GraphicsPipeline* graphicsPipeline = nullptr;
        Descriptor*       descriptor       = nullptr;
        Mesh*             mesh             = nullptr;
};
