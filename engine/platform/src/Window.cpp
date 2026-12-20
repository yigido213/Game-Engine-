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
    Input       input;
};

namespace {

Window::Impl* implOf(GLFWwindow* w) { return static_cast<Window::Impl*>(glfwGetWindowUserPointer(w)); }

void keyCallback(GLFWwindow* w, int key, int /*scancode*/, int action, int /*mods*/) {
    if (key >= 0) {
        implOf(w)->input.onKey(key, action != GLFW_RELEASE);
    }
}

void mouseButtonCallback(GLFWwindow* w, int button, int action, int /*mods*/) {
    implOf(w)->input.onMouseButton(button, action != GLFW_RELEASE);
}

void cursorCallback(GLFWwindow* w, double x, double y) {
    implOf(w)->input.onCursor(static_cast<f32>(x), static_cast<f32>(y));
}

void scrollCallback(GLFWwindow* w, double /*xOffset*/, double yOffset) {
    implOf(w)->input.onScroll(static_cast<f32>(yOffset));
}

} // namespace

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
    glfwSetWindowUserPointer(m_impl->handle, m_impl.get());
    glfwSetKeyCallback(m_impl->handle, keyCallback);
    glfwSetMouseButtonCallback(m_impl->handle, mouseButtonCallback);
    glfwSetCursorPosCallback(m_impl->handle, cursorCallback);
    glfwSetScrollCallback(m_impl->handle, scrollCallback);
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

void Window::pollEvents() {
    m_impl->input.beginFrame();
    glfwPollEvents();
}

const Input& Window::input() const { return m_impl->input; }

void Window::requestClose() { glfwSetWindowShouldClose(m_impl->handle, GLFW_TRUE); }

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
