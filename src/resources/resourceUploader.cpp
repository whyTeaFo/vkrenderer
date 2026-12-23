#include <array>
#include <stdexcept>

#include "resourceUploader.hpp"
#include "core/vulkanContext.hpp"

void ResourceUploader::initialize(VulkanContext& vulkanContext, vk::raii::CommandPool& commandPool) {
    this->vulkanContext = &vulkanContext;
    this->commandPool = &commandPool;
}

vk::raii::CommandBuffer ResourceUploader::beginSingleTimeCommands() {
    vk::CommandBufferAllocateInfo allocInfo{.commandPool = **commandPool, .level = vk::CommandBufferLevel::ePrimary, .commandBufferCount = 1};
    vk::raii::CommandBuffer       commandBuffer = std::move(vk::raii::CommandBuffers(vulkanContext->getDevice(), allocInfo).front());

    vk::CommandBufferBeginInfo beginInfo{.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit};
    commandBuffer.begin(beginInfo);

    return std::move(commandBuffer);
}

void ResourceUploader::endSingleTimeCommands(vk::raii::CommandBuffer&& commandBuffer) {
    commandBuffer.end();

    vk::SubmitInfo submitInfo{.commandBufferCount = 1, .pCommandBuffers = &*commandBuffer};
    vulkanContext->getQueue().submit(submitInfo, nullptr);
    vulkanContext->getQueue().waitIdle();
}

void ResourceUploader::copyBuffer(vk::raii::Buffer& srcBuffer, vk::raii::Buffer& dstBuffer, vk::DeviceSize size) {
    vk::raii::CommandBuffer commandCopyBuffer = beginSingleTimeCommands();

    commandCopyBuffer.copyBuffer(*srcBuffer, *dstBuffer, vk::BufferCopy{.size = size});   // BufferCopy(srcBuffer offset, dstBuffer offset, size)

    endSingleTimeCommands(std::move(commandCopyBuffer));
}

void ResourceUploader::copyBufferToImage(vk::raii::CommandBuffer& commandBuffer,
                                         const vk::raii::Buffer& buffer,
                                         vk::raii::Image& image,
                                         uint32_t width,
                                         uint32_t height) {
    vk::BufferImageCopy region{.bufferOffset   = 0,
                               .bufferRowLength   = 0,
                               .bufferImageHeight = 0,
                               .imageSubresource  = {.aspectMask = vk::ImageAspectFlagBits::eColor, .mipLevel = 0, .baseArrayLayer = 0, .layerCount = 1},
                               .imageOffset       = {0, 0, 0},
                               .imageExtent       = {width, height, 1}};
    commandBuffer.copyBufferToImage(*buffer, *image, vk::ImageLayout::eTransferDstOptimal, region);
}

// to improved: loading multiple levels from a file pregenerated
void ResourceUploader::generateMipmaps(vk::raii::CommandBuffer& commandBuffer,
                                       vk::raii::Image& image,
                                       vk::Format imageFormat,
                                       int32_t texWidth,
                                       int32_t texHeight,
                                       uint32_t mipLevels) {
    // Check if image format supports linear blit-ing
    vk::FormatProperties formatProperties = vulkanContext->getPhysicalDevice().getFormatProperties(imageFormat);
    if (!(formatProperties.optimalTilingFeatures & vk::FormatFeatureFlagBits::eSampledImageFilterLinear)) {
        throw std::runtime_error("texture image format does not support linear blitting!");
    }

    vk::ImageMemoryBarrier barrier = {.srcAccessMask     = vk::AccessFlagBits::eTransferWrite,
                                      .dstAccessMask       = vk::AccessFlagBits::eTransferRead,
                                      .oldLayout           = vk::ImageLayout::eTransferDstOptimal,
                                      .newLayout           = vk::ImageLayout::eTransferSrcOptimal,
                                      .srcQueueFamilyIndex = vk::QueueFamilyIgnored,
                                      .dstQueueFamilyIndex = vk::QueueFamilyIgnored,
                                      .image               = *image,
                                      .subresourceRange    = {.aspectMask = vk::ImageAspectFlagBits::eColor, .levelCount = 1, .layerCount = 1}};

    int32_t mipWidth  = texWidth;
    int32_t mipHeight = texHeight;

    for (uint32_t i = 1; i < mipLevels; i++) {
        barrier.subresourceRange.baseMipLevel = i - 1;
        barrier.oldLayout                     = vk::ImageLayout::eTransferDstOptimal;
        barrier.newLayout                     = vk::ImageLayout::eTransferSrcOptimal;
        barrier.srcAccessMask                 = vk::AccessFlagBits::eTransferWrite;
        barrier.dstAccessMask                 = vk::AccessFlagBits::eTransferRead;

        commandBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eTransfer, {}, {}, {}, barrier);

        vk::ImageBlit blit = {.srcSubresource = {.aspectMask = vk::ImageAspectFlagBits::eColor, .mipLevel = i - 1, .layerCount = 1},
                              .srcOffsets     = std::array<vk::Offset3D, 2>({{}, {mipWidth, mipHeight, 1}}),
                              .dstSubresource = {.aspectMask = vk::ImageAspectFlagBits::eColor, .mipLevel = i, .layerCount = 1},
                              .dstOffsets     = std::array<vk::Offset3D, 2>({{}, {1 < mipWidth ? mipWidth / 2 : 1, 1 < mipHeight ? mipHeight / 2 : 1, 1}})};
        commandBuffer.blitImage(*image, vk::ImageLayout::eTransferSrcOptimal, *image, vk::ImageLayout::eTransferDstOptimal, blit, vk::Filter::eLinear);

        barrier.oldLayout     = vk::ImageLayout::eTransferSrcOptimal;
        barrier.newLayout     = vk::ImageLayout::eShaderReadOnlyOptimal;
        barrier.srcAccessMask = vk::AccessFlagBits::eTransferRead;
        barrier.dstAccessMask = vk::AccessFlagBits::eShaderRead;

        commandBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eFragmentShader, {}, {}, {}, barrier);

        if (1 < mipWidth) {
            mipWidth /= 2;
        }
        if (1 < mipHeight) {
            mipHeight /= 2;
        }
    }
    // transition the last mip level
    barrier.subresourceRange.baseMipLevel = mipLevels - 1;
    barrier.oldLayout                     = vk::ImageLayout::eTransferDstOptimal;
    barrier.newLayout                     = vk::ImageLayout::eShaderReadOnlyOptimal;
    barrier.srcAccessMask                 = vk::AccessFlagBits::eTransferWrite;
    barrier.dstAccessMask                 = vk::AccessFlagBits::eShaderRead;

    commandBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eFragmentShader, {}, {}, {}, barrier);
}
