#include <cstring>

#include "mesh.hpp"
#include "core/vulkanContext.hpp"
#include "resources/resourceUploader.hpp"
#include "model.hpp"

void Mesh::initialize(VulkanContext& vulkanContext, ResourceUploader& resourceUploader, const Model& model) {
    indexCount = static_cast<uint32_t>(model.getIndices().size());
    createVertexBuffer(vulkanContext, resourceUploader, model);
    createIndexBuffer(vulkanContext, resourceUploader, model);
}

void Mesh::bind(vk::raii::CommandBuffer& commandBuffer) const {
    commandBuffer.bindVertexBuffers(0, *vertexBuffer.getBuffer(), {0});
    commandBuffer.bindIndexBuffer(*indexBuffer.getBuffer(), 0, vk::IndexTypeValue<uint32_t>::value);
}

const vk::raii::Buffer& Mesh::getVertexBuffer() const {
    return vertexBuffer.getBuffer();
}

const vk::raii::Buffer& Mesh::getIndexBuffer() const {
    return indexBuffer.getBuffer();
}

uint32_t Mesh::getIndexCount() const {
    return indexCount;
}

void Mesh::createVertexBuffer(VulkanContext& vulkanContext, ResourceUploader& resourceUploader, const Model& model) {
    const auto&    vertices   = model.getVertices();
    vk::DeviceSize bufferSize = static_cast<vk::DeviceSize>(sizeof(Vertex)) * vertices.size();

    Buffer stagingBuffer;
    stagingBuffer.initialize(vulkanContext,
                             bufferSize,
                             vk::BufferUsageFlagBits::eTransferSrc,
                             vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

    void* dataStaging = stagingBuffer.getMemory().mapMemory(0, bufferSize);
    memcpy(dataStaging, vertices.data(), bufferSize);
    stagingBuffer.getMemory().unmapMemory();

    vertexBuffer.initialize(vulkanContext,
                            bufferSize,
                            vk::BufferUsageFlagBits::eVertexBuffer | vk::BufferUsageFlagBits::eTransferDst,
                            vk::MemoryPropertyFlagBits::eDeviceLocal);

    resourceUploader.copyBuffer(stagingBuffer.getBuffer(), vertexBuffer.getBuffer(), bufferSize);
}

void Mesh::createIndexBuffer(VulkanContext& vulkanContext, ResourceUploader& resourceUploader, const Model& model) {
    const auto&    indices    = model.getIndices();
    vk::DeviceSize bufferSize = static_cast<vk::DeviceSize>(sizeof(uint32_t)) * indices.size();

    Buffer stagingBuffer;
    stagingBuffer.initialize(vulkanContext,
                             bufferSize,
                             vk::BufferUsageFlagBits::eTransferSrc,
                             vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

    void* dataStaging = stagingBuffer.getMemory().mapMemory(0, bufferSize);
    memcpy(dataStaging, indices.data(), bufferSize);
    stagingBuffer.getMemory().unmapMemory();

    indexBuffer.initialize(vulkanContext,
                           bufferSize,
                           vk::BufferUsageFlagBits::eIndexBuffer | vk::BufferUsageFlagBits::eTransferDst,
                           vk::MemoryPropertyFlagBits::eDeviceLocal);

    resourceUploader.copyBuffer(stagingBuffer.getBuffer(), indexBuffer.getBuffer(), bufferSize);
}
