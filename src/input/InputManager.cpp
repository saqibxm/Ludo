#include "InputManager.hpp"
#include <cstring>

namespace Ludo {

// Store one instance per window for callback routing
static InputManager* s_instance = nullptr;

InputManager::InputManager(GLFWwindow* window) : m_window(window) {
    s_instance = this;
    m_keyDown.fill(false);
    m_keyPressed.fill(false);
    m_keyDownPrev.fill(false);

    glfwSetKeyCallback         (window, _cbKey);
    glfwSetMouseButtonCallback (window, _cbMouseButton);
    glfwSetCursorPosCallback   (window, _cbCursorPos);
    glfwSetScrollCallback      (window, _cbScroll);
    glfwSetFramebufferSizeCallback(window, _cbFramebuffer);

    double mx, my;
    glfwGetCursorPos(window, &mx, &my);
    m_prevX = mx; m_prevY = my;
    m_mouse.x = mx; m_mouse.y = my;
}

void InputManager::beginFrame() {
    m_mouse.dx     = m_mouse.x - m_prevX;
    m_mouse.dy     = m_mouse.y - m_prevY;
    m_prevX        = m_mouse.x;
    m_prevY        = m_mouse.y;
    m_mouse.scroll = 0.0;

    // Compute one-frame pressed state
    for (int i = 0; i < 512; ++i) {
        m_keyPressed[i] = m_keyDown[i] && !m_keyDownPrev[i];
    }
    m_keyDownPrev = m_keyDown;
}

bool InputManager::isKeyDown(int k) const {
    if (k < 0 || k >= 512) return false;
    return m_keyDown[static_cast<size_t>(k)];
}

bool InputManager::isKeyPressed(int k) const {
    if (k < 0 || k >= 512) return false;
    return m_keyPressed[static_cast<size_t>(k)];
}

// ── GLFW callbacks ─────────────────────────────────────────────────────────

void InputManager::_cbKey(GLFWwindow*, int key, int /*sc*/, int action, int mods) {
    if (!s_instance) return;
    if (key >= 0 && key < 512) {
        s_instance->m_keyDown[static_cast<size_t>(key)] = (action != GLFW_RELEASE);
    }
    if (s_instance->onKey) s_instance->onKey(key, 0, action, mods);
}

void InputManager::_cbMouseButton(GLFWwindow*, int btn, int action, int mods) {
    if (!s_instance) return;
    if (btn >= 0 && btn < 3)
        s_instance->m_mouse.buttons[btn] = (action == GLFW_PRESS);
    if (s_instance->onMouseButton) s_instance->onMouseButton(btn, action, mods);
}

void InputManager::_cbCursorPos(GLFWwindow*, double x, double y) {
    if (!s_instance) return;
    s_instance->m_mouse.x = x;
    s_instance->m_mouse.y = y;
    if (s_instance->onMouseMove) s_instance->onMouseMove(x, y);
}

void InputManager::_cbScroll(GLFWwindow*, double xoff, double yoff) {
    if (!s_instance) return;
    s_instance->m_mouse.scroll += yoff;
    if (s_instance->onScroll) s_instance->onScroll(xoff, yoff);
}

void InputManager::_cbFramebuffer(GLFWwindow*, int w, int h) {
    if (!s_instance) return;
    if (s_instance->onResize) s_instance->onResize(w, h);
}

} // namespace Ludo
