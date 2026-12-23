#pragma once

#include <cstdint>

#include <vulkan/vulkan_raii.hpp>

#include "resources/buffer.hpp"

class VulkanContext;
class ResourceUploader;
class Model;

class Mesh {
    public:
        void initialize(VulkanContext& vulkanContext, ResourceUploader& resourceUploader, const Model& model);
        void bind(vk::raii::CommandBuffer& commandBuffer) const;

        const vk::raii::Buffer& getVertexBuffer() const;
        const vk::raii::Buffer& getIndexBuffer() const;
        uint32_t                getIndexCount() const;

    private:
        void createVertexBuffer(VulkanContext& vulkanContext, ResourceUploader& resourceUploader, const Model& model);
        void createIndexBuffer(VulkanContext& vulkanContext, ResourceUploader& resourceUploader, const Model& model);

    private:
        Buffer   vertexBuffer;
        Buffer   indexBuffer;
        uint32_t indexCount = 0;
};
