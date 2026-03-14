#include "Dice.hpp"
#include <chrono>

namespace Ludo {

Dice::Dice(DiceMode mode, unsigned seed)
    : m_mode(mode),
      m_dist(1, DICE_MAX)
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

    // Start roll animation
    m_anim.rolling    = true;
    m_anim.rollTimer  = 0.8f;  // 0.8 s animation
    return r;
}

void Dice::updateAnimation(float dt) {
    if (!m_anim.rolling) return;
    m_anim.rollTimer -= dt;
    if (m_anim.rollTimer <= 0.f) {
        m_anim.rolling     = false;
        m_anim.rollTimer   = 0.f;
        m_anim.displayFace = m_last.die1;
    } else {
        // Cycle faces quickly to give "tumbling" effect
        m_anim.displayFace = m_dist(m_rng);
    }
}

} // namespace Ludo
