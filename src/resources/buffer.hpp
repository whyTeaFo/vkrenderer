#pragma once

#include <vulkan/vulkan_raii.hpp>

class VulkanContext;

class Buffer {
    public:
        void initialize(VulkanContext& vulkanContext,
                        vk::DeviceSize size,
                        vk::BufferUsageFlags usage,
                        vk::MemoryPropertyFlags properties);

        vk::raii::Buffer& getBuffer();
        const vk::raii::Buffer& getBuffer() const;
        vk::raii::DeviceMemory& getMemory();

    private:
        vk::raii::DeviceMemory bufferMemory = nullptr;
        vk::raii::Buffer       buffer       = nullptr;
};
