#pragma once

#include "window.hpp"
#include "vulkanContext.hpp"
#include "renderer/renderer.hpp"

class Application {
    public:
        void run();

    private:
        void initVulkan();
        void mainLoop();

    private:
        Window window{800, 600, "miku"};
        VulkanContext vulkanContext;
        Renderer renderer;
};
