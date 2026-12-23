#pragma once

#include <cstdint>

#include <vulkan/vulkan_raii.hpp>

#include "resources/buffer.hpp"

constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

struct FrameContext {
    vk::raii::CommandBuffer commandBuffer          = nullptr;
    Buffer                  uniformBuffer;
    void*                   uniformBufferMapped    = nullptr;
    vk::raii::Semaphore     presentCompleteSemaphore = nullptr;
    vk::raii::Fence         inFlightFence          = nullptr;
};
