#include "Dice.hpp"
#include <glm/gtc/quaternion.hpp>
#include <chrono>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Ludo {

// Precomputed orientations to bring face N on top (+Y axis)
// Cube face layout: +Y=1, -Y=6, +Z=2, -Z=5, +X=3, -X=4
// Cross-product derivation:
//   face 2 (+Z→+Y): rotate -90° around X
//   face 3 (+X→+Y): rotate +90° around Z
//   face 4 (-X→+Y): rotate -90° around Z
//   face 5 (-Z→+Y): rotate +90° around X
//   face 6 (-Y→+Y): rotate 180° around X
static const glm::quat FACE_UP[6] = {
    glm::quat{1.f, 0.f, 0.f, 0.f},                                      // 1 (+Y already up)
    glm::angleAxis(glm::radians(-90.f), glm::vec3(1.f, 0.f, 0.f)),      // 2 (+Z → +Y)
    glm::angleAxis(glm::radians( 90.f), glm::vec3(0.f, 0.f, 1.f)),      // 3 (+X → +Y)
    glm::angleAxis(glm::radians(-90.f), glm::vec3(0.f, 0.f, 1.f)),      // 4 (-X → +Y)
    glm::angleAxis(glm::radians( 90.f), glm::vec3(1.f, 0.f, 0.f)),      // 5 (-Z → +Y)
    glm::angleAxis(glm::radians(180.f), glm::vec3(1.f, 0.f, 0.f)),      // 6 (-Y → +Y)
};

Dice::Dice(DiceMode mode, unsigned seed)
    : m_mode(mode), m_dist(1, DICE_MAX)
{
    if (seed == 0) {
        seed = static_cast<unsigned>(
            std::chrono::steady_clock::now().time_since_epoch().count());
    }
    m_rng.seed(seed);
}

DiceResult Dice::roll() {
    DiceResult r;
    r.mode = m_mode;
    r.die1 = m_dist(m_rng);
    r.die2 = (m_mode == DiceMode::PairOfDice) ? m_dist(m_rng) : 0;
    m_last = r;

    // Start physics animation
    m_anim.rolling      = true;
    m_anim.rollTimer    = m_anim.rollDuration;
    m_anim.currentRot   = glm::quat(1.f, 0.f, 0.f, 0.f);
    m_anim.finalRot     = FACE_UP[r.die1 - 1];
    m_anim.angularSpeed = 12.f;
    m_anim.bounceY      = 0.f;

    // Random tumble axis
    std::uniform_real_distribution<float> fd(-1.f, 1.f);
    float ax = fd(m_rng), ay = fd(m_rng), az = fd(m_rng);
    float len = std::sqrt(ax*ax + ay*ay + az*az);
    if (len < 0.01f) { ax = 1.f; ay = 0.f; az = 0.f; len = 1.f; }
    m_anim.rotAxis = {ax / len, ay / len, az / len};

    return r;
}

void Dice::updateAnimation(float dt) {
    if (!m_anim.rolling) return;

    m_anim.rollTimer -= dt;

    if (m_anim.rollTimer <= 0.f) {
        m_anim.rolling     = false;
        m_anim.rollTimer   = 0.f;
        m_anim.bounceY     = 0.f;
        m_anim.currentRot  = m_anim.finalRot;
        m_anim.displayFace = m_last.die1;
        return;
    }

    float elapsed = m_anim.rollDuration - m_anim.rollTimer;
    float t = elapsed / m_anim.rollDuration;  // 0 → 1

    // Bounce: ~3 peaks, amplitude fades with (1-t)
    static constexpr float BOUNCE_FREQUENCY = 3.2f;  // ~3 bounces before settling
    m_anim.bounceY = std::abs(std::sin(t * static_cast<float>(M_PI) * BOUNCE_FREQUENCY))
                     * (1.f - t) * 0.9f;

    if (t < 0.70f) {
        // Tumble phase: angular speed eases out
        float spinFactor = 1.f - (t / 0.70f);
        m_anim.angularSpeed = 12.f * spinFactor * spinFactor;
        glm::quat delta = glm::angleAxis(m_anim.angularSpeed * dt, m_anim.rotAxis);
        m_anim.currentRot = glm::normalize(delta * m_anim.currentRot);
    } else {
        // Settle phase: slerp toward the face-up rotation
        m_anim.angularSpeed = 0.f;
        float k = std::min(1.f, dt * 7.f);
        m_anim.currentRot = glm::normalize(
            glm::slerp(m_anim.currentRot, m_anim.finalRot, k));
    }

    // Flicker display face while rolling
    m_anim.displayFace = m_dist(m_rng);
}

} // namespace Ludo
