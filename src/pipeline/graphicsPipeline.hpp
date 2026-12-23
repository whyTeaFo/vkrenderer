#pragma once

#include <string>

#include <vulkan/vulkan_raii.hpp>

class VulkanContext;

class GraphicsPipeline {
    public:
        void initialize(VulkanContext& vulkanContext,
                        vk::Format colorFormat,
                        vk::Format depthFormat,
                        vk::SampleCountFlagBits msaaSamples,
                        vk::raii::DescriptorSetLayout& descriptorSetLayout,
                        const std::string& shaderPath);

        vk::raii::Pipeline&       getPipeline();
        vk::raii::PipelineLayout& getLayout();

    private:
        vk::raii::PipelineLayout pipelineLayout   = nullptr;
        vk::raii::Pipeline       graphicsPipeline = nullptr;
};
