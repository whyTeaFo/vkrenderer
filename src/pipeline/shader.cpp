#include "shader.hpp"

#include "core/vulkanContext.hpp"
#include "utils/fileUtils.hpp"

void Shader::initialize(VulkanContext& vulkanContext, const std::string& filename) {
    std::vector<char> code = fileUtils::readFile(filename);

    vk::ShaderModuleCreateInfo createInfo{ .codeSize = code.size() * sizeof(char), .pCode = reinterpret_cast<const uint32_t*>(code.data()) };
    shaderModule = vk::raii::ShaderModule(vulkanContext.getDevice(), createInfo);
}

vk::raii::ShaderModule& Shader::getShaderModule() {
    return shaderModule;
}
