#pragma once

#include <string>

#include <vulkan/vulkan_raii.hpp>

class VulkanContext;

class Shader {
    public:
        void initialize(VulkanContext& vulkanContext, const std::string& filename);

        vk::raii::ShaderModule& getShaderModule();

    private:
        vk::raii::ShaderModule shaderModule = nullptr;
};
