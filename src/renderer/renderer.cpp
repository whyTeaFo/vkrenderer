#include <cassert>
#include <chrono>
#include <cstring>
#include <stdexcept>

#include <glm/gtc/matrix_transform.hpp>

#include "renderer.hpp"
#include "core/vulkanContext.hpp"
#include "core/window.hpp"
#include "scene/uniforms.hpp"

namespace {
    const std::string MODEL_PATH   = "assets/models/viking_room.obj";
    const std::string TEXTURE_PATH = "assets/textures/viking_room.png";
    const std::string SHADER_PATH  = "build/shaders/slang.spv";
}

void Renderer::initialize(VulkanContext& vulkanContext, Window& window) {
    this->window = &window;
    this->vulkanContext = &vulkanContext;

    swapChain.initialize(vulkanContext, window);
    renderTarget.initialize(vulkanContext, swapChain);

    descriptor.initialize(vulkanContext, MAX_FRAMES_IN_FLIGHT);
    graphicsPipeline.initialize(vulkanContext,
                                swapChain.getFormat().format,
                                renderTarget.getDepthFormat(),
                                vulkanContext.getMsaaSamples(),
                                descriptor.getSetLayout(),
                                SHADER_PATH);

    createCommandPool();
    resourceUploader.initialize(vulkanContext, commandPool);

    texture.initialize(vulkanContext, resourceUploader, TEXTURE_PATH);

    model.load(MODEL_PATH);
    mesh.initialize(vulkanContext, resourceUploader, model);

    createUniformBuffers();
    descriptor.createSets(frames, texture);
    createCommandBuffers();

    createSyncObjects();

    scenePass.initialize(swapChain, renderTarget, graphicsPipeline, descriptor, mesh);
    frameIndex = 0;
}

void Renderer::drawFrame() {
    vk::raii::Device& device = vulkanContext->getDevice();
    vk::raii::Queue&  queue  = vulkanContext->getQueue();

    auto fenceResult = device.waitForFences(*frames[frameIndex].inFlightFence, vk::True, UINT64_MAX);
    if (fenceResult != vk::Result::eSuccess) {
        throw std::runtime_error("failed to wait for fence!");
    }

    auto [result, imageIndex] = swapChain.getSwapChain().acquireNextImage(UINT64_MAX, *frames[frameIndex].presentCompleteSemaphore, nullptr);
    if (result == vk::Result::eErrorOutOfDateKHR) {
        recreateSwapChain();
        return;
    }
    if (result != vk::Result::eSuccess && result != vk::Result::eSuboptimalKHR) {
        assert(result == vk::Result::eTimeout || result == vk::Result::eNotReady);
        throw std::runtime_error("failed to acquire swap chain image!");
    }
    device.resetFences(*frames[frameIndex].inFlightFence); // set drawFence to unsignal

    updateUniformBuffer(frameIndex);

    scenePass.record(frames[frameIndex].commandBuffer, imageIndex, frameIndex);

    vk::PipelineStageFlags waitDestinationStageMask(vk::PipelineStageFlagBits::eColorAttachmentOutput);
    const vk::SubmitInfo   submitInfo{.waitSemaphoreCount   = 1,
                                      .pWaitSemaphores      = &*frames[frameIndex].presentCompleteSemaphore,
                                      .pWaitDstStageMask    = &waitDestinationStageMask,
                                      .commandBufferCount   = 1,
                                      .pCommandBuffers      = &*frames[frameIndex].commandBuffer,
                                      .signalSemaphoreCount = 1,
                                      .pSignalSemaphores    = &*renderFinishedSemaphores[imageIndex]};
    queue.submit(submitInfo, *frames[frameIndex].inFlightFence);

    // Presentation
    const vk::PresentInfoKHR presentInfoKHR{
        .waitSemaphoreCount = 1,
        .pWaitSemaphores    = &*renderFinishedSemaphores[imageIndex],
        .swapchainCount     = 1,
        .pSwapchains        = &*swapChain.getSwapChain(),
        .pImageIndices      = &imageIndex};

    result = queue.presentKHR(presentInfoKHR);
    bool framebufferResized = window->wasFramebufferResized();
    if ((result == vk::Result::eSuboptimalKHR) || (result == vk::Result::eErrorOutOfDateKHR) || framebufferResized) {
        recreateSwapChain();
    } else {
        // There are no other success codes than eSuccess; on any error code, presentKHR already threw an exception.
        assert(result == vk::Result::eSuccess);
    }

    frameIndex = (frameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
}

void Renderer::createCommandPool() {
    vk::CommandPoolCreateInfo poolInfo{.flags            = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
                                       .queueFamilyIndex = vulkanContext->getQueueIndex()};
    commandPool = vk::raii::CommandPool(vulkanContext->getDevice(), poolInfo);
}

void Renderer::createUniformBuffers() {
    assert(frames.empty());
    frames.reserve(MAX_FRAMES_IN_FLIGHT);

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        frames.emplace_back();
        FrameContext& frame = frames.back();

        vk::DeviceSize bufferSize = sizeof(UniformBufferObject);
        frame.uniformBuffer.initialize(*vulkanContext,
                                       bufferSize,
                                       vk::BufferUsageFlagBits::eUniformBuffer,
                                       vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);
        frame.uniformBufferMapped = frame.uniformBuffer.getMemory().mapMemory(0, bufferSize);
    }
}

void Renderer::createCommandBuffers() {
    vk::CommandBufferAllocateInfo allocInfo{ .commandPool = *commandPool, .level = vk::CommandBufferLevel::ePrimary, .commandBufferCount = MAX_FRAMES_IN_FLIGHT };
    auto commandBuffers = vk::raii::CommandBuffers(vulkanContext->getDevice(), allocInfo);
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        frames[i].commandBuffer = std::move(commandBuffers[i]);
    }
}

void Renderer::createSyncObjects() {
    assert(renderFinishedSemaphores.empty());

    renderFinishedSemaphores.reserve(swapChain.getImages().size());
    for (size_t i = 0; i < swapChain.getImages().size(); i++) {
        renderFinishedSemaphores.emplace_back(vulkanContext->getDevice(), vk::SemaphoreCreateInfo());
    }
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        frames[i].presentCompleteSemaphore = vk::raii::Semaphore(vulkanContext->getDevice(), vk::SemaphoreCreateInfo());
        frames[i].inFlightFence = vk::raii::Fence(vulkanContext->getDevice(), vk::FenceCreateInfo{.flags = vk::FenceCreateFlagBits::eSignaled});
    }
}

void Renderer::updateUniformBuffer(uint32_t currentImage) {
    static auto startTime = std::chrono::high_resolution_clock::now();

    auto currentTime = std::chrono::high_resolution_clock::now();
    float time       = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();

    vk::Extent2D extent = swapChain.getExtent();

    UniformBufferObject ubo{};
    ubo.model = glm::rotate(glm::mat4(1.0f), time * glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    ubo.view = glm::lookAt(glm::vec3(2.0f, 2.0f, 2.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    ubo.proj = glm::perspective(glm::radians(45.0f), static_cast<float>(extent.width) / static_cast<float>(extent.height), 0.1f, 10.0f);

    memcpy(frames[currentImage].uniformBufferMapped, &ubo, sizeof(ubo));
}

void Renderer::recreateSwapChain() {
    if (swapChain.recreate(*vulkanContext, *window)) {
        renderTarget.recreate(*vulkanContext, swapChain);
    }
}
