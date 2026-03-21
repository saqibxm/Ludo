#include "AIController.hpp"
#include <algorithm>
#include <climits>

namespace Ludo {

int AIController::scoreMove(
    const std::vector<Player>& players,
    int activePlayerIdx,
    const MoveOption& move)
{
    const Player& actor = players[static_cast<size_t>(activePlayerIdx)];
    const Piece&  piece = actor.piece(move.pieceIndex);

    int score = 0;

    // Finishing a piece is the top priority
    if (move.finishes) score += 1000;

    // Capturing an opponent sends their piece home – very valuable
    if (move.capture) score += 500;

    // Entering the home column is safe progress
    if (move.enterHomeCol && !move.finishes) score += 200;

    // Bringing a piece from home base
    if (move.enterBoard) score += 100;

    // Progress bonus: prefer advancing pieces that are already active and far along
    if (piece.isActive()) {
        const int colorIdx  = static_cast<int>(actor.color());
        const int entryIdx  = ENTRY_INDEX_4P[colorIdx];
        int traveled = (piece.pathPos() - entryIdx + MAIN_PATH_4P) % MAIN_PATH_4P;
        score += traveled;  // favour pieces closer to home
    }

    if (piece.inHomeCol()) {
        score += 300 + piece.homeColPos() * 10;
    }

    // Slightly prefer higher die values (move more squares)
    score += move.dieValue;

    return score;
}

MoveOption AIController::pickMove(
    const std::vector<Player>& players,
    int activePlayerIdx,
    const std::vector<MoveOption>& moves,
    const DiceResult& /*dice*/)
{
    if (moves.empty()) {
        // Should never happen, but return a dummy
        return MoveOption{};
    }

    // Find the move with the highest score
    const MoveOption* best = &moves[0];
    int bestScore = INT_MIN;
    for (const auto& m : moves) {
        int s = scoreMove(players, activePlayerIdx, m);
        if (s > bestScore) {
            bestScore = s;
            best = &m;
        }
    }
    return *best;
}

} // namespace Ludo
