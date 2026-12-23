#include <stdexcept>

#include "window.hpp"

Window::Window(uint32_t width, uint32_t height, const std::string& title){
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    window = glfwCreateWindow(static_cast<int>(width), static_cast<int>(height), title.c_str(), nullptr, nullptr);
    if (!window) {
        throw std::runtime_error(
            "Failed to create GLFW window!"
        );
    }

    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
    // call framebufferResizeCallback() when framebuffer resizes
}

bool Window::windowShouldClose() const {
    return glfwWindowShouldClose(window);
};

void Window::pollEvents() const {
    glfwPollEvents();
};

void Window::waitEvents() const {
    glfwWaitEvents();
}

std::pair<uint32_t, uint32_t> Window::getFramebufferSize() const {
    int width = 0, height = 0;
    glfwGetFramebufferSize(window, &width, &height);
    return {static_cast<uint32_t>(width), static_cast<uint32_t>(height)};
};

GLFWwindow* Window::getGLFWwindow() const {
    return window;
};

bool Window::wasFramebufferResized(){
    bool resized = framebufferResized;
    framebufferResized = false;
    return resized;
};

void Window::framebufferResizeCallback(GLFWwindow* window, int width, int height) {
    auto* w = static_cast<Window*>(glfwGetWindowUserPointer(window));
    w->framebufferResized = true;
};