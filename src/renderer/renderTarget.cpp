#include "renderTarget.hpp"

#include "core/vulkanContext.hpp"
#include "utils/vulkanUtils.hpp"
#include "swapChain.hpp"

void RenderTarget::initialize(VulkanContext& vulkanContext, SwapChain& swapChain) {
    createColorResources(vulkanContext, swapChain);
    createDepthResources(vulkanContext, swapChain);
}

void RenderTarget::recreate(VulkanContext& vulkanContext, SwapChain& swapChain) {
    cleanup();
    createColorResources(vulkanContext, swapChain);
    createDepthResources(vulkanContext, swapChain);
}

void RenderTarget::cleanup() {
    colorImageView = nullptr;
    depthImageView = nullptr;
    colorImage.reset();
    depthImage.reset();
}

vk::raii::Image& RenderTarget::getColorImage() {
    return colorImage.getImage();
}

vk::raii::ImageView& RenderTarget::getColorImageView() {
    return colorImageView;
}

vk::raii::Image& RenderTarget::getDepthImage() {
    return depthImage.getImage();
}

vk::raii::ImageView& RenderTarget::getDepthImageView() {
    return depthImageView;
}

vk::Format RenderTarget::getDepthFormat() const {
    return depthFormat;
}

void RenderTarget::createColorResources(VulkanContext& vulkanContext, SwapChain& swapChain) {
    vk::Extent2D extent      = swapChain.getExtent();
    vk::Format   colorFormat = swapChain.getFormat().format;

    colorImage.initialize(vulkanContext,
                          extent.width,
                          extent.height,
                          1,
                          vulkanContext.getMsaaSamples(),
                          colorFormat,
                          vk::ImageTiling::eOptimal,
                          vk::ImageUsageFlagBits::eTransientAttachment | vk::ImageUsageFlagBits::eColorAttachment,
                          vk::MemoryPropertyFlagBits::eDeviceLocal);
    colorImageView = vulkanUtils::createImageView(vulkanContext.getDevice(), *colorImage.getImage(), colorFormat, vk::ImageAspectFlagBits::eColor, 1);
}

void RenderTarget::createDepthResources(VulkanContext& vulkanContext, SwapChain& swapChain) {
    vk::Extent2D extent = swapChain.getExtent();

    depthFormat = vulkanUtils::findSupportedFormat(vulkanContext.getPhysicalDevice(),
                                                   {vk::Format::eD32Sfloat, vk::Format::eD32SfloatS8Uint, vk::Format::eD24UnormS8Uint},
                                                   vk::ImageTiling::eOptimal,
                                                   vk::FormatFeatureFlagBits::eDepthStencilAttachment);
    depthImage.initialize(vulkanContext,
                          extent.width,
                          extent.height,
                          1,
                          vulkanContext.getMsaaSamples(),
                          depthFormat,
                          vk::ImageTiling::eOptimal,
                          vk::ImageUsageFlagBits::eDepthStencilAttachment,
                          vk::MemoryPropertyFlagBits::eDeviceLocal);
    depthImageView = vulkanUtils::createImageView(vulkanContext.getDevice(), *depthImage.getImage(), depthFormat, vk::ImageAspectFlagBits::eDepth, 1);
}
