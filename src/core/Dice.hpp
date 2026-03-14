#pragma once
#include "Types.hpp"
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

// Visual state for animation
struct DiceAnimState {
    float rollTimer{0.f};    // seconds remaining in roll animation
    bool  rolling{false};
    int   displayFace{1};    // face currently shown while rolling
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
