#include <array>

#include "descriptor.hpp"
#include "core/vulkanContext.hpp"
#include "scene/uniforms.hpp"

void Descriptor::initialize(VulkanContext& vulkanContext, uint32_t maxFramesInFlight) {
    this->vulkanContext = &vulkanContext;
    this->maxFramesInFlight = maxFramesInFlight;
    createDescriptorSetLayout();
}

void Descriptor::createSets(const std::vector<FrameContext>& frames, Texture& texture) {
    createDescriptorPool();

    std::vector<vk::DescriptorSetLayout> layouts(maxFramesInFlight, *descriptorSetLayout);
    vk::DescriptorSetAllocateInfo        allocInfo{.descriptorPool     = *descriptorPool,
                                                   .descriptorSetCount = static_cast<uint32_t>(layouts.size()),
                                                   .pSetLayouts        = layouts.data()};
    descriptorSets = vulkanContext->getDevice().allocateDescriptorSets(allocInfo);
    for (size_t i = 0; i < maxFramesInFlight; i++) {
        vk::DescriptorBufferInfo bufferInfo{ .buffer = *frames[i].uniformBuffer.getBuffer(), .offset = 0, .range = sizeof(UniformBufferObject) };
        vk::DescriptorImageInfo  imageInfo{.sampler = *texture.getSampler(), .imageView = *texture.getImageView(), .imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal};
        std::array<vk::WriteDescriptorSet, 2> descriptorWrites{{{.dstSet          = *descriptorSets[i],
                                                                 .dstBinding      = 0,
                                                                 .dstArrayElement = 0,
                                                                 .descriptorCount = 1,
                                                                 .descriptorType  = vk::DescriptorType::eUniformBuffer,
                                                                 .pBufferInfo     = &bufferInfo},
                                                                {.dstSet          = *descriptorSets[i],
                                                                 .dstBinding      = 1,
                                                                 .dstArrayElement = 0,
                                                                 .descriptorCount = 1,
                                                                 .descriptorType  = vk::DescriptorType::eCombinedImageSampler,
                                                                 .pImageInfo      = &imageInfo}}};
        vulkanContext->getDevice().updateDescriptorSets(descriptorWrites, {});
    }
}

vk::raii::DescriptorSetLayout& Descriptor::getSetLayout() {
    return descriptorSetLayout;
}

vk::raii::DescriptorSet& Descriptor::getSet(uint32_t index) {
    return descriptorSets[index];
}

void Descriptor::createDescriptorSetLayout() {
    std::array<vk::DescriptorSetLayoutBinding, 2> bindings{
        {{.binding = 0, .descriptorType = vk::DescriptorType::eUniformBuffer, .descriptorCount = 1, .stageFlags = vk::ShaderStageFlagBits::eVertex},
         {.binding = 1, .descriptorType = vk::DescriptorType::eCombinedImageSampler, .descriptorCount = 1, .stageFlags = vk::ShaderStageFlagBits::eFragment}}};
    vk::DescriptorSetLayoutCreateInfo layoutInfo{.bindingCount = static_cast<uint32_t>(bindings.size()), .pBindings = bindings.data()};
    descriptorSetLayout = vk::raii::DescriptorSetLayout(vulkanContext->getDevice(), layoutInfo);
}

void Descriptor::createDescriptorPool() {
    std::array<vk::DescriptorPoolSize, 2> poolSize{{{.type = vk::DescriptorType::eUniformBuffer, .descriptorCount = maxFramesInFlight},
                                                    {.type = vk::DescriptorType::eCombinedImageSampler, .descriptorCount = maxFramesInFlight}}};
    vk::DescriptorPoolCreateInfo          poolInfo{.flags         = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
                                                   .maxSets       = maxFramesInFlight,
                                                   .poolSizeCount = static_cast<uint32_t>(poolSize.size()),
                                                   .pPoolSizes    = poolSize.data()};
    descriptorPool = vk::raii::DescriptorPool(vulkanContext->getDevice(), poolInfo);
}
