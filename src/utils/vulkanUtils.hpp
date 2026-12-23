#pragma once

#include <cstdint>
#include <vector>

#include <vulkan/vulkan_raii.hpp>

namespace vulkanUtils {
    uint32_t findMemoryType(vk::raii::PhysicalDevice const& physicalDevice,
                            uint32_t typeFilter,
                            vk::MemoryPropertyFlags properties);

    vk::Format findSupportedFormat(vk::raii::PhysicalDevice const& physicalDevice,
                                   const std::vector<vk::Format>& candidates,
                                   vk::ImageTiling tiling,
                                   vk::FormatFeatureFlags features);

    vk::raii::ImageView createImageView(vk::raii::Device const& device,
                                        vk::Image const& image,
                                        vk::Format format,
                                        vk::ImageAspectFlagBits aspectFlags,
                                        uint32_t mipLevels);

    void transitionImageLayout(vk::raii::CommandBuffer& commandBuffer,
                               const vk::Image& image,
                               vk::ImageLayout old_layout,
                               vk::ImageLayout new_layout,
                               vk::AccessFlags2 src_access_mask,
                               vk::AccessFlags2 dst_access_mask,
                               vk::PipelineStageFlags2 src_stage_mask,
                               vk::PipelineStageFlags2 dst_stage_mask,
                               vk::ImageAspectFlagBits image_aspect_flags,
                               uint32_t mipLevels);
}
