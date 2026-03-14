#pragma once
#include "../render/GLIncludes.hpp"
#include <glm/glm.hpp>
#include <functional>
#include <array>

namespace Ludo {

// Centralised input management: registers GLFW callbacks and exposes
// per-frame state queries.

struct MouseState {
    double x{0}, y{0};
    double dx{0}, dy{0};
    bool   buttons[3]{false,false,false}; // L, R, M
    double scroll{0};
};

class InputManager {
public:
    explicit InputManager(GLFWwindow* window);
    ~InputManager() = default;

    // Must be called at the start of each frame to latch deltas
    void beginFrame();

    // Key query
    bool isKeyDown(int glfwKey) const;
    bool isKeyPressed(int glfwKey) const;   // true only the frame it went down

    // Mouse query
    const MouseState& mouse() const { return m_mouse; }
    bool  isMouseButtonDown(int btn) const { return m_mouse.buttons[btn]; }

    // Callbacks (set by Application)
    std::function<void(int,int,int,int)> onKey;
    std::function<void(int,int,int)>     onMouseButton;
    std::function<void(double,double)>   onMouseMove;
    std::function<void(double,double)>   onScroll;
    std::function<void(int,int)>         onResize;

    // Internal GLFW callbacks – do not call directly
    static void _cbKey         (GLFWwindow*,int,int,int,int);
    static void _cbMouseButton (GLFWwindow*,int,int,int);
    static void _cbCursorPos   (GLFWwindow*,double,double);
    static void _cbScroll      (GLFWwindow*,double,double);
    static void _cbFramebuffer (GLFWwindow*,int,int);

private:
    GLFWwindow* m_window;
    MouseState  m_mouse;
    double      m_prevX{0}, m_prevY{0};

    std::array<bool,512> m_keyDown{};
    std::array<bool,512> m_keyPressed{};  // true for one frame only
    std::array<bool,512> m_keyDownPrev{};
};

} // namespace Ludo
