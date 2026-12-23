#pragma once

#include <cstdint>
#include <string>

#include <vulkan/vulkan_raii.hpp>

#include "image.hpp"

class VulkanContext;
class ResourceUploader;

class Texture {
    public:
        void initialize(VulkanContext& vulkanContext, ResourceUploader& resourceUploader, const std::string& filename);

        vk::raii::ImageView& getImageView();
        vk::raii::Sampler&   getSampler();
        uint32_t             getMipLevels() const;

    private:
        uint32_t            mipLevels = 0;
        Image               image;
        vk::raii::ImageView imageView = nullptr;
        vk::raii::Sampler   sampler   = nullptr;
};
