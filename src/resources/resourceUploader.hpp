#pragma once

#include <cstdint>

#include <vulkan/vulkan_raii.hpp>

class VulkanContext;

class ResourceUploader {
    public:
        void initialize(VulkanContext& vulkanContext, vk::raii::CommandPool& commandPool);

        vk::raii::CommandBuffer beginSingleTimeCommands();
        void endSingleTimeCommands(vk::raii::CommandBuffer&& commandBuffer);
        void copyBuffer(vk::raii::Buffer& srcBuffer, vk::raii::Buffer& dstBuffer, vk::DeviceSize size);
        void copyBufferToImage(vk::raii::CommandBuffer& commandBuffer,
                               const vk::raii::Buffer& buffer,
                               vk::raii::Image& image,
                               uint32_t width,
                               uint32_t height);
        void generateMipmaps(vk::raii::CommandBuffer& commandBuffer,
                             vk::raii::Image& image,
                             vk::Format imageFormat,
                             int32_t texWidth,
                             int32_t texHeight,
                             uint32_t mipLevels);

    private:
        VulkanContext*        vulkanContext = nullptr;
        vk::raii::CommandPool* commandPool  = nullptr;
};
