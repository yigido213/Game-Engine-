#include "ge/platform/Window.h"

#include "ge/core/Log.h"

#include <GLFW/glfw3.h>

#include <atomic>
#include <stdexcept>

namespace ge {

namespace {

std::atomic<int> g_windowCount{0};

void glfwErrorCallback(int code, const char* description) {
    log::error("GLFW hatasi {}: {}", code, description);
}

} // namespace

struct Window::Impl {
    GLFWwindow* handle = nullptr;
};

Window::Window(const WindowDesc& desc) : m_impl(std::make_unique<Impl>()) {
    if (g_windowCount.fetch_add(1) == 0) {
        glfwSetErrorCallback(glfwErrorCallback);
        if (glfwInit() != GLFW_TRUE) {
            g_windowCount.fetch_sub(1);
            throw std::runtime_error("GLFW baslatilamadi");
        }
    }

    // OpenGL context'i olusturma; Vulkan kullanacagiz.
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, desc.resizable ? GLFW_TRUE : GLFW_FALSE);

    m_impl->handle = glfwCreateWindow(static_cast<int>(desc.width), static_cast<int>(desc.height),
                                      desc.title.c_str(), nullptr, nullptr);
    if (m_impl->handle == nullptr) {
        if (g_windowCount.fetch_sub(1) == 1) {
            glfwTerminate();
        }
        throw std::runtime_error("Pencere olusturulamadi (ekran / display yok mu?)");
    }
    log::info("Pencere olusturuldu: {}x{}", desc.width, desc.height);
}

Window::~Window() {
    if (m_impl && m_impl->handle != nullptr) {
        glfwDestroyWindow(m_impl->handle);
    }
    if (g_windowCount.fetch_sub(1) == 1) {
        glfwTerminate();
    }
}

bool Window::shouldClose() const { return glfwWindowShouldClose(m_impl->handle) == GLFW_TRUE; }

void Window::pollEvents() { glfwPollEvents(); }

u32 Window::width() const {
    int w = 0, h = 0;
    glfwGetFramebufferSize(m_impl->handle, &w, &h);
    return static_cast<u32>(w);
}

u32 Window::height() const {
    int w = 0, h = 0;
    glfwGetFramebufferSize(m_impl->handle, &w, &h);
    return static_cast<u32>(h);
}

void* Window::nativeHandle() const { return m_impl->handle; }

} // namespace ge
