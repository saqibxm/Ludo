#pragma once
#include "../core/Player.hpp"
#include "../core/GameRules.hpp"
#include <vector>

namespace Ludo {

// Simple heuristic AI that evaluates available moves and picks the best one.
// Priority (highest first):
//  1. Finish a piece (move into centre)
//  2. Capture an opponent
//  3. Enter home column
//  4. Bring a piece from home base onto the board (if roll is 6)
//  5. Advance the piece that is furthest along the path
class AIController {
public:
    static MoveOption pickMove(
        const std::vector<Player>& players,
        int                        activePlayerIdx,
        const std::vector<MoveOption>& moves,
        const DiceResult&          dice);

private:
    // Score a single move – higher = better
    static int scoreMove(
        const std::vector<Player>& players,
        int                        activePlayerIdx,
        const MoveOption&          move);
};

} // namespace Ludo
