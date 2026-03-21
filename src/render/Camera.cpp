#include "Camera.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

namespace Ludo {

Camera::Camera() { resetView(); }

void Camera::resetView() {
    m_yaw          = 45.f;
    m_pitch        = 55.f;
    m_targetYaw    = 45.f;
    m_targetPitch  = 55.f;
    m_distance     = 22.f;
    m_target       = glm::vec3(0.f);
}

glm::mat4 Camera::viewMatrix() const {
    float yawR   = glm::radians(m_yaw);
    float pitchR = glm::radians(m_pitch);

    glm::vec3 pos;
    pos.x = m_target.x + m_distance * std::cos(pitchR) * std::sin(yawR);
    pos.y = m_target.y + m_distance * std::sin(pitchR);
    pos.z = m_target.z + m_distance * std::cos(pitchR) * std::cos(yawR);

    return glm::lookAt(pos, m_target, glm::vec3(0.f, 1.f, 0.f));
}

glm::mat4 Camera::projectionMatrix() const {
    return glm::perspective(glm::radians(m_fovY), m_aspect, 0.1f, 200.f);
}

void Camera::orbit(float dYaw, float dPitch) {
    m_targetYaw   += dYaw;
    m_targetPitch  = std::clamp(m_targetPitch + dPitch, MIN_PITCH, MAX_PITCH);
}

void Camera::zoom(float dDistance) {
    m_distance = std::clamp(m_distance + dDistance, MIN_DIST, MAX_DIST);
}

void Camera::pan(float dx, float dy) {
    // Build right and up vectors in world space
    float yawR   = glm::radians(m_yaw);
    float pitchR = glm::radians(m_pitch);

    glm::vec3 forward{
        std::cos(pitchR) * std::sin(yawR),
        std::sin(pitchR),
        std::cos(pitchR) * std::cos(yawR)
    };
    glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0,1,0)));
    glm::vec3 up    = glm::normalize(glm::cross(right, forward));

    m_target -= right * dx;
    m_target += up    * dy;
}

void Camera::update(float dt) {
    float k = std::min(1.f, SMOOTH_K * dt);
    m_yaw   += (m_targetYaw   - m_yaw)   * k;
    m_pitch += (m_targetPitch - m_pitch) * k;
}

} // namespace Ludo
