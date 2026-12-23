#include <stdexcept>

#include "vulkanUtils.hpp"

uint32_t vulkanUtils::findMemoryType(vk::raii::PhysicalDevice const& physicalDevice,
                                     uint32_t typeFilter,
                                     vk::MemoryPropertyFlags properties) {
    vk::PhysicalDeviceMemoryProperties memProperties = physicalDevice.getMemoryProperties();
    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
        if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
            return i;
        }
    }
    throw std::runtime_error("failed to find suitable memory type!");
}

vk::Format vulkanUtils::findSupportedFormat(vk::raii::PhysicalDevice const& physicalDevice,
                                            const std::vector<vk::Format>& candidates,
                                            vk::ImageTiling tiling,
                                            vk::FormatFeatureFlags features) {
    for (const auto format : candidates) {
        vk::FormatProperties props = physicalDevice.getFormatProperties(format);
        if (((tiling == vk::ImageTiling::eLinear) && ((props.linearTilingFeatures & features) == features)) ||
            ((tiling == vk::ImageTiling::eOptimal) && ((props.optimalTilingFeatures & features) == features))) {
            return format;
        }
    }

    throw std::runtime_error("failed to find supported format!");
}

vk::raii::ImageView vulkanUtils::createImageView(vk::raii::Device const& device,
                                                 vk::Image const& image,
                                                 vk::Format format,
                                                 vk::ImageAspectFlagBits aspectFlags,
                                                 uint32_t mipLevels) {
    vk::ImageViewCreateInfo viewInfo{
        .image            = image,
        .viewType         = vk::ImageViewType::e2D,
        .format           = format,
        .subresourceRange = {.aspectMask = aspectFlags, .baseMipLevel = 0, .levelCount = mipLevels, .baseArrayLayer = 0, .layerCount = 1}};
    return vk::raii::ImageView(device, viewInfo);
}

void vulkanUtils::transitionImageLayout(vk::raii::CommandBuffer& commandBuffer,
                                        const vk::Image& image,
                                        vk::ImageLayout old_layout,
                                        vk::ImageLayout new_layout,
                                        vk::AccessFlags2 src_access_mask,
                                        vk::AccessFlags2 dst_access_mask,
                                        vk::PipelineStageFlags2 src_stage_mask,
                                        vk::PipelineStageFlags2 dst_stage_mask,
                                        vk::ImageAspectFlagBits image_aspect_flags,
                                        uint32_t mipLevels) {
    vk::ImageMemoryBarrier2 barrier = {
        .srcStageMask        = src_stage_mask,
        .srcAccessMask       = src_access_mask,
        .dstStageMask        = dst_stage_mask,
        .dstAccessMask       = dst_access_mask,
        .oldLayout           = old_layout,
        .newLayout           = new_layout,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image               = image,
        .subresourceRange    = {
            .aspectMask     = image_aspect_flags,
            .baseMipLevel   = 0,
            .levelCount     = mipLevels,
            .baseArrayLayer = 0,
            .layerCount     = 1}};
    vk::DependencyInfo dependency_info = {
        .dependencyFlags         = {},
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers    = &barrier};
    commandBuffer.pipelineBarrier2(dependency_info);
}
