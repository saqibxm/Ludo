#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Ludo {

// Orbit camera: rotates around a target point, supporting board rotation.
// Inspired by Chess Titans' board rotation via right-mouse drag.
class Camera {
public:
    Camera();

    // ── Properties ────────────────────────────────────────────────────────────
    glm::vec3 target()   const { return m_target; }
    float     distance() const { return m_distance; }
    float     yaw()      const { return m_yaw; }       // horizontal rotation (degrees)
    float     pitch()    const { return m_pitch; }     // vertical  rotation  (degrees)

    // ── Matrices ──────────────────────────────────────────────────────────────
    glm::mat4 viewMatrix()       const;
    glm::mat4 projectionMatrix() const;

    // ── Interaction ───────────────────────────────────────────────────────────
    void orbit(float dYaw, float dPitch);     // rotate (e.g. right-mouse drag)
    void zoom(float dDistance);               // scroll wheel
    void pan(float dx, float dy);            // middle-mouse or shift-drag

    void setAspect(float aspect)  { m_aspect = aspect; }
    float aspect() const          { return m_aspect; }
    void setFovY(float fovDeg)    { m_fovY = fovDeg; }

    // Snap the camera back to the default top-ish view
    void resetView();

    // Smooth interpolation towards target orientation
    void update(float dt);
    void setTargetYaw  (float y) { m_targetYaw   = y; }
    void setTargetPitch(float p) { m_targetPitch = p; }

private:
    glm::vec3 m_target{0.f, 0.f, 0.f};
    float     m_distance{22.f};
    float     m_yaw   {45.f};
    float     m_pitch {55.f};
    float     m_targetYaw  {45.f};
    float     m_targetPitch{55.f};
    float     m_aspect{16.f / 9.f};
    float     m_fovY  {45.f};

    static constexpr float MIN_PITCH  = 10.f;
    static constexpr float MAX_PITCH  = 89.f;
    static constexpr float MIN_DIST   = 5.f;
    static constexpr float MAX_DIST   = 60.f;
    static constexpr float SMOOTH_K   = 8.f;  // smoothing coefficient
};

} // namespace Ludo
