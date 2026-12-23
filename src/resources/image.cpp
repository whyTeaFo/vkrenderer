#include "image.hpp"

#include "core/vulkanContext.hpp"
#include "utils/vulkanUtils.hpp"

void Image::initialize(VulkanContext& vulkanContext,
                       uint32_t width,
                       uint32_t height,
                       uint32_t mipLevels,
                       vk::SampleCountFlagBits numSamples,
                       vk::Format format,
                       vk::ImageTiling tiling,
                       vk::ImageUsageFlags usage,
                       vk::MemoryPropertyFlags properties) {
    vk::ImageCreateInfo imageInfo{.imageType   = vk::ImageType::e2D,
                                  .format      = format,
                                  .extent      = {width, height, 1},
                                  .mipLevels   = mipLevels,
                                  .arrayLayers = 1,
                                  .samples     = numSamples,
                                  .tiling      = tiling,
                                  .usage       = usage,
                                  .sharingMode = vk::SharingMode::eExclusive};

    image = vk::raii::Image(vulkanContext.getDevice(), imageInfo);

    vk::MemoryRequirements memRequirements = image.getMemoryRequirements();
    vk::MemoryAllocateInfo allocInfo{.allocationSize  = memRequirements.size,
                                     .memoryTypeIndex = vulkanUtils::findMemoryType(vulkanContext.getPhysicalDevice(), memRequirements.memoryTypeBits, properties)};
    imageMemory = vk::raii::DeviceMemory(vulkanContext.getDevice(), allocInfo);
    image.bindMemory(*imageMemory, 0);
}

void Image::reset() {
    image = nullptr;
    imageMemory = nullptr;
}

vk::raii::Image& Image::getImage() {
    return image;
}
