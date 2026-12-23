#pragma once

#include <cstdint>
#include <vector>

#include <vulkan/vulkan_raii.hpp>

#include "renderer/frameContext.hpp"
#include "resources/texture.hpp"

class VulkanContext;

class Descriptor {
    public:
        void initialize(VulkanContext& vulkanContext, uint32_t maxFramesInFlight);
        void createSets(const std::vector<FrameContext>& frames, Texture& texture);

        vk::raii::DescriptorSetLayout& getSetLayout();
        vk::raii::DescriptorSet&       getSet(uint32_t index);

    private:
        void createDescriptorSetLayout();
        void createDescriptorPool();

    private:
        VulkanContext*                        vulkanContext     = nullptr;
        uint32_t                              maxFramesInFlight = 0;
        vk::raii::DescriptorSetLayout         descriptorSetLayout = nullptr;
        vk::raii::DescriptorPool              descriptorPool      = nullptr;
        std::vector<vk::raii::DescriptorSet>  descriptorSets;
};
