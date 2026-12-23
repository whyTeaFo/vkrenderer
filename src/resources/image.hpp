#pragma once

#include <cstdint>

#include <vulkan/vulkan_raii.hpp>

class VulkanContext;

class Image {
    public:
        void initialize(VulkanContext& vulkanContext,
                        uint32_t width,
                        uint32_t height,
                        uint32_t mipLevels,
                        vk::SampleCountFlagBits numSamples,
                        vk::Format format,
                        vk::ImageTiling tiling,
                        vk::ImageUsageFlags usage,
                        vk::MemoryPropertyFlags properties);
        void reset();

        vk::raii::Image& getImage();

    private:
        vk::raii::DeviceMemory imageMemory = nullptr;
        vk::raii::Image        image       = nullptr;
};
