#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>

#include "texture.hpp"
#include "core/vulkanContext.hpp"
#include "utils/vulkanUtils.hpp"
#include "buffer.hpp"
#include "resourceUploader.hpp"

void Texture::initialize(VulkanContext& vulkanContext, ResourceUploader& resourceUploader, const std::string& filename) {
    int      texWidth, texHeight, texChannels;
    stbi_uc* pixels = stbi_load(filename.c_str(), &texWidth, &texHeight, &texChannels, STBI_rgb_alpha);

    if (!pixels) {
        throw std::runtime_error("failed to load texture image!");
    }

    vk::DeviceSize imageSize = static_cast<vk::DeviceSize>(texWidth) * texHeight * 4;

    mipLevels = static_cast<uint32_t>(std::floor(std::log2(std::max(texWidth, texHeight)))) + 1;

    Buffer stagingBuffer;
    stagingBuffer.initialize(vulkanContext,
                             imageSize,
                             vk::BufferUsageFlagBits::eTransferSrc,
                             vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);
    void* data = stagingBuffer.getMemory().mapMemory(0, imageSize);
    memcpy(data, pixels, imageSize);
    stagingBuffer.getMemory().unmapMemory();

    stbi_image_free(pixels);

    vk::Format textureFormat = vk::Format::eR8G8B8A8Srgb;
    image.initialize(vulkanContext,
                     texWidth,
                     texHeight,
                     mipLevels,
                     vk::SampleCountFlagBits::e1,
                     textureFormat,
                     vk::ImageTiling::eOptimal,
                     vk::ImageUsageFlagBits::eTransferSrc | vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eSampled,
                     vk::MemoryPropertyFlagBits::eDeviceLocal);

    vk::raii::CommandBuffer commandBuffer = resourceUploader.beginSingleTimeCommands();
    vulkanUtils::transitionImageLayout(commandBuffer,
                                       *image.getImage(),
                                       vk::ImageLayout::eUndefined,
                                       vk::ImageLayout::eTransferDstOptimal,
                                       {},
                                       vk::AccessFlagBits2::eTransferWrite,
                                       vk::PipelineStageFlagBits2::eTopOfPipe,
                                       vk::PipelineStageFlagBits2::eTransfer,
                                       vk::ImageAspectFlagBits::eColor,
                                       mipLevels);
    resourceUploader.copyBufferToImage(commandBuffer, stagingBuffer.getBuffer(), image.getImage(), static_cast<uint32_t>(texWidth), static_cast<uint32_t>(texHeight));
    resourceUploader.generateMipmaps(commandBuffer, image.getImage(), textureFormat, texWidth, texHeight, mipLevels);
    resourceUploader.endSingleTimeCommands(std::move(commandBuffer));

    imageView = vulkanUtils::createImageView(vulkanContext.getDevice(), *image.getImage(), textureFormat, vk::ImageAspectFlagBits::eColor, mipLevels);

    vk::PhysicalDeviceProperties properties = vulkanContext.getPhysicalDevice().getProperties();
    vk::SamplerCreateInfo        samplerInfo{.magFilter        = vk::Filter::eLinear,
                                             .minFilter        = vk::Filter::eLinear,
                                             .mipmapMode       = vk::SamplerMipmapMode::eLinear,
                                             .addressModeU     = vk::SamplerAddressMode::eRepeat,
                                             .addressModeV     = vk::SamplerAddressMode::eRepeat,
                                             .addressModeW     = vk::SamplerAddressMode::eRepeat,
                                             .mipLodBias       = 0.0f,
                                             .anisotropyEnable = vk::True,
                                             .maxAnisotropy    = properties.limits.maxSamplerAnisotropy,
                                             .compareEnable    = vk::False,
                                             .compareOp        = vk::CompareOp::eAlways,
                                             .minLod           = 0.0f,
                                             .maxLod           = vk::LodClampNone};
    sampler = vk::raii::Sampler(vulkanContext.getDevice(), samplerInfo);
}

vk::raii::ImageView& Texture::getImageView() {
    return imageView;
}

vk::raii::Sampler& Texture::getSampler() {
    return sampler;
}

uint32_t Texture::getMipLevels() const {
    return mipLevels;
}
