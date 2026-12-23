#pragma once

#include <vulkan/vulkan_raii.hpp>

#include "resources/image.hpp"

class VulkanContext;
class SwapChain;

class RenderTarget {
    public:
        void initialize(VulkanContext& vulkanContext, SwapChain& swapChain);
        void recreate(VulkanContext& vulkanContext, SwapChain& swapChain);
        void cleanup();

        vk::raii::Image&     getColorImage();
        vk::raii::ImageView& getColorImageView();
        vk::raii::Image&     getDepthImage();
        vk::raii::ImageView& getDepthImageView();
        vk::Format           getDepthFormat() const;

    private:
        void createColorResources(VulkanContext& vulkanContext, SwapChain& swapChain);
        void createDepthResources(VulkanContext& vulkanContext, SwapChain& swapChain);

    private:
        vk::Format           depthFormat{};
        Image                colorImage;
        vk::raii::ImageView  colorImageView = nullptr;
        Image                depthImage;
        vk::raii::ImageView  depthImageView = nullptr;
};
