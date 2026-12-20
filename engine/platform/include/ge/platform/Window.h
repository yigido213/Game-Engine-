#pragma once

#include "ge/core/Types.h"
#include "ge/input/Input.h"

#include <memory>
#include <string>

namespace ge {

struct WindowDesc {
    std::string title  = "Game Engine";
    u32         width  = 1280;
    u32         height = 720;
    bool        resizable = true;
};

/// Isletim sistemi penceresi. API'ye bagimsiz (OpenGL context'i yok);
/// Vulkan surface'i renderer modulu tarafindan olusturulacak.
class Window {
public:
    explicit Window(const WindowDesc& desc);
    ~Window();

    Window(const Window&)            = delete;
    Window& operator=(const Window&) = delete;

    [[nodiscard]] bool shouldClose() const;
    /// Kare basi: input durumunu sifirlar, sonra isletim sistemi olaylarini isler ve `input()`i besler.
    void pollEvents();

    /// Bu pencerenin klavye/fare durumu.
    [[nodiscard]] const Input& input() const;

    /// Pencerenin kapanmasini ister (shouldClose() true olur).
    void requestClose();

    [[nodiscard]] u32 width() const;
    [[nodiscard]] u32 height() const;

    /// Platforma ozgu ham handle (GLFWwindow*). Sadece renderer/platform kodu kullanmali.
    [[nodiscard]] void* nativeHandle() const;

    /// Uygulama detayi (GLFW callback'leri erisir); disaridan kullanmayin.
    struct Impl;

private:
    std::unique_ptr<Impl> m_impl;
};

} // namespace ge
