#pragma once

#include <cstdint>
#include <vector>

#include <vulkan/vulkan_raii.hpp>

class Window;
class VulkanContext;

class SwapChain {
    public:
        void initialize(VulkanContext& vulkanContext, Window& window);
        bool recreate(VulkanContext& vulkanContext, Window& window);

        vk::raii::SwapchainKHR&          getSwapChain();
        vk::SurfaceFormatKHR             getFormat() const;
        vk::Extent2D                     getExtent() const;

        std::vector<vk::Image>&           getImages();
        std::vector<vk::raii::ImageView>& getImageViews();

        vk::raii::ImageView& getImageView(uint32_t index);
        vk::Image            getImage(uint32_t index) const;
        uint32_t             getImageCount() const;

    private:
        void createSwapChain(VulkanContext& vulkanContext, Window& window);
        void createImageViews(VulkanContext& vulkanContext);
        void cleanup();

    private:
        vk::raii::SwapchainKHR           swapChain    = nullptr;
        std::vector<vk::Image>           images;
        vk::SurfaceFormatKHR             surfaceFormat{};
        vk::Extent2D                     extent{};
        std::vector<vk::raii::ImageView> imageViews;
};
