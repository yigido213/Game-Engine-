#include "ge/input/Input.h"

namespace ge {

namespace {

bool inRange(int index, usize limit) { return index >= 0 && static_cast<usize>(index) < limit; }

} // namespace

void Input::beginFrame() {
    m_keyPressed.fill(false);
    m_keyReleased.fill(false);
    m_mousePressed.fill(false);
    m_mouseReleased.fill(false);
    m_mouseDelta = {};
    m_scroll     = 0.0f;
}

bool Input::keyDown(Key key) const { return m_keyDown[static_cast<usize>(key) % kMaxKeys]; }
bool Input::keyPressed(Key key) const { return m_keyPressed[static_cast<usize>(key) % kMaxKeys]; }
bool Input::keyReleased(Key key) const { return m_keyReleased[static_cast<usize>(key) % kMaxKeys]; }

bool Input::mouseDown(MouseButton button) const { return m_mouseDown[static_cast<usize>(button)]; }
bool Input::mousePressed(MouseButton button) const { return m_mousePressed[static_cast<usize>(button)]; }
bool Input::mouseReleased(MouseButton button) const { return m_mouseReleased[static_cast<usize>(button)]; }

void Input::onKey(int code, bool down) {
    if (!inRange(code, kMaxKeys)) {
        return;
    }
    const auto i = static_cast<usize>(code);
    if (down && !m_keyDown[i]) {
        m_keyDown[i]    = true;
        m_keyPressed[i] = true;
    } else if (!down && m_keyDown[i]) {
        m_keyDown[i]     = false;
        m_keyReleased[i] = true;
    }
}

void Input::onMouseButton(int button, bool down) {
    if (!inRange(button, kMaxMouseButtons)) {
        return;
    }
    const auto i = static_cast<usize>(button);
    if (down && !m_mouseDown[i]) {
        m_mouseDown[i]    = true;
        m_mousePressed[i] = true;
    } else if (!down && m_mouseDown[i]) {
        m_mouseDown[i]     = false;
        m_mouseReleased[i] = true;
    }
}

void Input::onCursor(f32 x, f32 y) {
    const Vec2 pos{x, y};
    if (m_hasCursor) {
        m_mouseDelta += pos - m_mousePos;
    }
    m_mousePos  = pos;
    m_hasCursor = true;
}

void Input::onScroll(f32 yOffset) { m_scroll += yOffset; }

} // namespace ge
