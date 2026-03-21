#pragma once
#include "Types.hpp"
#include "Player.hpp"
#include "Dice.hpp"
#include <vector>
#include <optional>

namespace Ludo {

// Represents one legal move a player can make
struct MoveOption {
    int  pieceIndex{-1};    // which piece (0-3) to move
    int  dieValue{0};       // which die value is consumed
    bool enterBoard{false}; // true if this move brings the piece from home base
    bool capture{false};    // true if this move captures an opponent
    bool finishes{false};   // true if this move finishes the piece
    bool enterHomeCol{false}; // true if piece enters home column
};

class GameRules {
public:
    // Compute all legal moves for the active player given a dice result
    static std::vector<MoveOption> legalMoves(
        const std::vector<Player>& players,
        int                        activePlayerIdx,
        const DiceResult&          dice);

    // Apply a move and update the game state; returns true if the player
    // rolled a 6 (or double in pair-mode) and gets another turn
    static bool applyMove(
        std::vector<Player>& players,
        int                  activePlayerIdx,
        const MoveOption&    move,
        int&                 rankCounter);

    // Returns true when the supplied piece can be captured by a landing piece
    static bool canCapture(
        const Piece& landing,
        const Piece& target,
        const std::vector<Player>& players);

    // Check for stacking: if a square has multiple same-colour pieces it forms
    // a block that cannot be passed or captured
    static int  stackCount(const std::vector<Player>& players,
                           const glm::ivec2& cell,
                           PlayerColor color);

    // Returns true if the path square has an opposing block (≥2 pieces of
    // a different colour) blocking passage
    static bool isBlockedBy(const std::vector<Player>& players,
                            const glm::ivec2& cell,
                            PlayerColor movingColor);

private:
    // Wrapped path index arithmetic
    static int  advancePath(int current, int steps);

    // Build a move for moving a piece 'steps' spaces on the main path / HC
    static std::optional<MoveOption> buildMove(
        const std::vector<Player>& players,
        int  activePlayerIdx,
        int  pieceIdx,
        int  steps);
};

} // namespace Ludo
