#include "buffer.hpp"

#include "core/vulkanContext.hpp"
#include "utils/vulkanUtils.hpp"

void Buffer::initialize(VulkanContext& vulkanContext,
                        vk::DeviceSize size,
                        vk::BufferUsageFlags usage,
                        vk::MemoryPropertyFlags properties) {
    vk::BufferCreateInfo bufferInfo{.size = size, .usage = usage, .sharingMode = vk::SharingMode::eExclusive};
    buffer = vk::raii::Buffer(vulkanContext.getDevice(), bufferInfo);

    vk::MemoryRequirements memRequirements = buffer.getMemoryRequirements();
    vk::MemoryAllocateInfo allocInfo{.allocationSize  = memRequirements.size,
                                     .memoryTypeIndex = vulkanUtils::findMemoryType(vulkanContext.getPhysicalDevice(), memRequirements.memoryTypeBits, properties)};
    bufferMemory = vk::raii::DeviceMemory(vulkanContext.getDevice(), allocInfo);
    buffer.bindMemory(*bufferMemory, 0);
}

vk::raii::Buffer& Buffer::getBuffer() {
    return buffer;
}

const vk::raii::Buffer& Buffer::getBuffer() const {
    return buffer;
}

vk::raii::DeviceMemory& Buffer::getMemory() {
    return bufferMemory;
}
