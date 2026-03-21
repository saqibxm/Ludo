#pragma once
#include "Types.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <random>
#include <array>

namespace Ludo {

// Result of one roll (supports single die and pair)
struct DiceResult {
    int die1{0};
    int die2{0};      // 0 when using single-die mode
    DiceMode mode{DiceMode::SingleDie};

    int total()   const { return die1 + die2; }
    bool isSix()  const { return die1 == DICE_MAX || die2 == DICE_MAX; }
    bool isDouble() const { return mode == DiceMode::PairOfDice && die1 == die2; }
};

// Visual state for physics-based dice animation
struct DiceAnimState {
    float rollTimer{0.f};        // time remaining in roll animation
    float rollDuration{1.4f};    // total duration in seconds
    bool  rolling{false};
    int   displayFace{1};        // face shown while rolling (random flicker)

    // Physics-like tumble
    glm::vec3 rotAxis{1.f, 0.f, 0.f};          // current tumble axis
    float     angularSpeed{0.f};                 // rad/s (eases to 0)
    glm::quat currentRot{1.f, 0.f, 0.f, 0.f};  // current orientation
    glm::quat finalRot  {1.f, 0.f, 0.f, 0.f};  // target orientation (result face up)

    // Bounce
    float bounceY{0.f};  // vertical offset above rest position
};

class Dice {
public:
    explicit Dice(DiceMode mode = DiceMode::SingleDie, unsigned seed = 0);

    // Roll and return result
    DiceResult roll();

    DiceMode   mode()   const { return m_mode; }
    void       setMode(DiceMode m) { m_mode = m; }

    // Last roll result
    const DiceResult& lastResult() const { return m_last; }

    // Visual animation
    DiceAnimState& animState() { return m_anim; }
    const DiceAnimState& animState() const { return m_anim; }
    void   updateAnimation(float dt);

private:
    DiceMode      m_mode;
    std::mt19937  m_rng;
    std::uniform_int_distribution<int> m_dist;
    DiceResult    m_last;
    DiceAnimState m_anim;
};

} // namespace Ludo
