#pragma once

#include <vulkan/vulkan_raii.hpp>

#include "window.hpp"

class VulkanContext {
    public:
        void initialize(Window& window);

        void deviceWaitIdle() const;

        vk::raii::Instance& getInstance() ;
        vk::raii::SurfaceKHR& getSurface() ;
        vk::raii::PhysicalDevice& getPhysicalDevice() ;
        vk::raii::Device& getDevice() ;
        vk::raii::Queue& getQueue() ;

        uint32_t getQueueIndex() const;
        vk::SampleCountFlagBits getMsaaSamples() const;

    private:
        void createInstance();
        void setupDebugMessenger();
        void createSurface(Window& window);
        void pickPhysicalDevice();
        void createLogicalDevice();
        vk::SampleCountFlagBits getMaxUsableSampleCount();

    private:
        vk::raii::Context                context;
        vk::raii::Instance               instance       = nullptr;
        vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr;
        vk::raii::SurfaceKHR             surface        = nullptr;
        vk::raii::PhysicalDevice         physicalDevice = nullptr;
        vk::raii::Device                 device         = nullptr;
        vk::raii::Queue                  queue          = nullptr;
        uint32_t queueIndex = ~0;
        vk::SampleCountFlagBits          msaaSamples    = vk::SampleCountFlagBits::e1;  
};