#include <algorithm>
#include <cassert>
#include <limits>
#include <ranges>

#include "swapChain.hpp"
#include "core/vulkanContext.hpp"
#include "core/window.hpp"
#include "utils/vulkanUtils.hpp"

namespace {
    vk::SurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<vk::SurfaceFormatKHR>& availableFormats) {
        const auto formatIt = std::ranges::find_if(
            availableFormats,
            [](const auto &format) { return format.format == vk::Format::eB8G8R8A8Srgb && format.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear; });
        return formatIt != availableFormats.end() ? *formatIt : availableFormats[0];
    }

    vk::PresentModeKHR chooseSwapPresentMode(std::vector<vk::PresentModeKHR> const &availablePresentModes)
    {
        assert(std::ranges::any_of(availablePresentModes, [](auto presentMode) { return presentMode == vk::PresentModeKHR::eFifo; }));
        return std::ranges::any_of(availablePresentModes,
                                [](const vk::PresentModeKHR value) { return vk::PresentModeKHR::eMailbox == value; }) ?
                vk::PresentModeKHR::eMailbox :
                vk::PresentModeKHR::eFifo;
    }

    vk::Extent2D chooseSwapExtent(vk::SurfaceCapabilitiesKHR const &capabilities, Window& window)
    {
        // currentExtent is only set to the special "undefined" value described above
        // when the window manager lets us choose the extent ourselves; any other value
        // means the surface already dictates a fixed extent that we must use as-is.
        if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
        {
            return capabilities.currentExtent;
        }
        auto framebufferSize = window.getFramebufferSize();

        return {
            std::clamp<uint32_t>(framebufferSize.first, capabilities.minImageExtent.width, capabilities.maxImageExtent.width),
            std::clamp<uint32_t>(framebufferSize.second, capabilities.minImageExtent.height, capabilities.maxImageExtent.height)
        };
    }

    uint32_t chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const &surfaceCapabilities)
    {
        auto minImageCount = std::max(3u, surfaceCapabilities.minImageCount);
        if ((0 < surfaceCapabilities.maxImageCount) && (surfaceCapabilities.maxImageCount < minImageCount))
        {
            minImageCount = surfaceCapabilities.maxImageCount;
        }
        return minImageCount;
    }
}

void SwapChain::initialize(VulkanContext& vulkanContext, Window& window) {
    createSwapChain(vulkanContext, window);
    createImageViews(vulkanContext);
}

bool SwapChain::recreate(VulkanContext& vulkanContext, Window& window) {
    auto framebufferSize = window.getFramebufferSize();
    while ((framebufferSize.first == 0 || framebufferSize.second == 0) && !window.windowShouldClose()) {
        window.waitEvents();
        framebufferSize = window.getFramebufferSize();
    }
    if (window.windowShouldClose()) {
        return false;
    }

    vulkanContext.deviceWaitIdle();
    cleanup();
    createSwapChain(vulkanContext, window);
    createImageViews(vulkanContext);
    return true;
}

vk::raii::SwapchainKHR& SwapChain::getSwapChain() {
    return swapChain;
}

vk::SurfaceFormatKHR SwapChain::getFormat() const {
    return surfaceFormat;
}

vk::Extent2D SwapChain::getExtent() const {
    return extent;
}

std::vector<vk::Image>& SwapChain::getImages() {
    return images;
}

std::vector<vk::raii::ImageView>& SwapChain::getImageViews() {
    return imageViews;
}

vk::raii::ImageView& SwapChain::getImageView(uint32_t index) {
    return imageViews[index];
}

vk::Image SwapChain::getImage(uint32_t index) const {
    return images[index];
}

uint32_t SwapChain::getImageCount() const {
    return images.size();
}

void SwapChain::cleanup() {
    imageViews.clear();
    images.clear();
    swapChain = nullptr;
}

void SwapChain::createSwapChain(VulkanContext& vulkanContext, Window& window) {
    vk::SurfaceCapabilitiesKHR surfaceCapabilities = vulkanContext.getPhysicalDevice().getSurfaceCapabilitiesKHR( *vulkanContext.getSurface() );

    extent                                         = chooseSwapExtent(surfaceCapabilities, window);
    uint32_t minImageCount                         = chooseSwapMinImageCount(surfaceCapabilities);

    std::vector<vk::SurfaceFormatKHR> availableFormats = vulkanContext.getPhysicalDevice().getSurfaceFormatsKHR(*vulkanContext.getSurface());
    surfaceFormat                                      = chooseSwapSurfaceFormat(availableFormats);

    std::vector<vk::PresentModeKHR> availablePresentModes = vulkanContext.getPhysicalDevice().getSurfacePresentModesKHR(*vulkanContext.getSurface());
    vk::PresentModeKHR presentMode                        = chooseSwapPresentMode(availablePresentModes);

    vk::SwapchainCreateInfoKHR swapChainCreateInfo{.surface          = *vulkanContext.getSurface(),
                                                   .minImageCount    = minImageCount,
                                                   .imageFormat      = surfaceFormat.format,
                                                   .imageColorSpace  = surfaceFormat.colorSpace,
                                                   .imageExtent      = extent,
                                                   .imageArrayLayers = 1,
                                                   .imageUsage       = vk::ImageUsageFlagBits::eColorAttachment,
                                                   .imageSharingMode = vk::SharingMode::eExclusive,
                                                   .preTransform     = surfaceCapabilities.currentTransform,
                                                   .compositeAlpha   = vk::CompositeAlphaFlagBitsKHR::eOpaque,
                                                   .presentMode      = presentMode,
                                                   .clipped          = true};

    swapChain = vk::raii::SwapchainKHR(vulkanContext.getDevice(), swapChainCreateInfo);
    images = swapChain.getImages();
}

void SwapChain::createImageViews(VulkanContext& vulkanContext) {
    assert(imageViews.empty());

    imageViews.reserve(images.size());
    for (auto &image: images) {
        imageViews.emplace_back(vulkanUtils::createImageView(vulkanContext.getDevice(), image, surfaceFormat.format, vk::ImageAspectFlagBits::eColor, 1));
    }
}
