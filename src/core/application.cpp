#include "application.hpp"

void Application::run() {
    initVulkan();
    mainLoop();
}

void Application::initVulkan() {
    vulkanContext.initialize(window);
    renderer.initialize(vulkanContext, window);
}

void Application::mainLoop() {
    while (!window.windowShouldClose()) {
        window.pollEvents();
        renderer.drawFrame();
    }
    vulkanContext.deviceWaitIdle();
}
