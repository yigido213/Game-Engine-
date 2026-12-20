#pragma once

#include "ge/core/Types.h"
#include "ge/core/Vec.h"

#include <array>

namespace ge {

/// Tus kodlari GLFW ile ayni sayisal degerlere sahiptir (donusum tablosu gerekmez).
enum class Key : u16 {
    Unknown = 0,
    Space   = 32,
    Num0    = 48, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,
    A = 65, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
    Escape = 256, Enter, Tab, Backspace, Insert, Delete, Right, Left, Down, Up,
    F1 = 290, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
    LeftShift = 340, LeftControl, LeftAlt, LeftSuper,
    RightShift = 344, RightControl, RightAlt, RightSuper,
};

enum class MouseButton : u8 { Left = 0, Right = 1, Middle = 2 };

/// Klavye + fare durumu. Her kare basinda `beginFrame()` cagrilir; ardindan platform olaylari
/// `on*` fonksiyonlariyla beslenir. Oyun kodu yalnizca sorgu fonksiyonlarini kullanir.
class Input {
public:
    static constexpr usize kMaxKeys         = 512;
    static constexpr usize kMaxMouseButtons = 8;

    /// Kare basi: "bu karede basildi/birakildi", fare farki ve kaydirma sifirlanir.
    void beginFrame();

    [[nodiscard]] bool keyDown(Key key) const;      ///< Su an basili mi
    [[nodiscard]] bool keyPressed(Key key) const;   ///< Bu karede basildi mi
    [[nodiscard]] bool keyReleased(Key key) const;  ///< Bu karede birakildi mi

    [[nodiscard]] bool mouseDown(MouseButton button) const;
    [[nodiscard]] bool mousePressed(MouseButton button) const;
    [[nodiscard]] bool mouseReleased(MouseButton button) const;

    [[nodiscard]] Vec2 mousePosition() const { return m_mousePos; }  ///< Piksel, pencere sol ust = (0,0)
    [[nodiscard]] Vec2 mouseDelta() const { return m_mouseDelta; }   ///< Bu karedeki hareket
    [[nodiscard]] f32  scrollDelta() const { return m_scroll; }      ///< Bu karedeki dikey kaydirma

    // --- Platform katmani tarafindan cagrilir ---
    void onKey(int code, bool down);
    void onMouseButton(int button, bool down);
    void onCursor(f32 x, f32 y);
    void onScroll(f32 yOffset);

private:
    std::array<bool, kMaxKeys>         m_keyDown{};
    std::array<bool, kMaxKeys>         m_keyPressed{};
    std::array<bool, kMaxKeys>         m_keyReleased{};
    std::array<bool, kMaxMouseButtons> m_mouseDown{};
    std::array<bool, kMaxMouseButtons> m_mousePressed{};
    std::array<bool, kMaxMouseButtons> m_mouseReleased{};

    Vec2 m_mousePos{};
    Vec2 m_mouseDelta{};
    f32  m_scroll    = 0.0f;
    bool m_hasCursor = false;
};

} // namespace ge
