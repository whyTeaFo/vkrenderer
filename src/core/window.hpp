#pragma once

#include <cstdint>
#include <string>
#include <utility>

#include <GLFW/glfw3.h>
#include "glfw_guard.h"

class Window {
    public:
        Window(uint32_t width, uint32_t height, const std::string& title);

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        bool windowShouldClose() const;
        void pollEvents() const;
        void waitEvents() const;

        std::pair<uint32_t, uint32_t> getFramebufferSize() const;
        GLFWwindow* getGLFWwindow() const;
        bool wasFramebufferResized();

    private:
        static void framebufferResizeCallback(GLFWwindow* window, int width, int height);

    private:
        GlfwGuard glfwGuard;
        GLFWwindow *window = nullptr;
        bool framebufferResized = false;
};