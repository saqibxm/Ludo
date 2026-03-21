#include "GameRules.hpp"
#include <algorithm>

namespace Ludo {

// ── Helpers ───────────────────────────────────────────────────────────────────

int GameRules::advancePath(int current, int steps) {
    return (current + steps) % MAIN_PATH_4P;
}

int GameRules::stackCount(const std::vector<Player>& players,
                          const glm::ivec2& cell, PlayerColor color) {
    int cnt = 0;
    for (const auto& pl : players) {
        if (pl.color() != color) continue;
        for (const auto& pc : pl.pieces()) {
            if ((pc.isActive() || pc.inHomeCol()) && pc.gridPos() == cell)
                ++cnt;
        }
    }
    return cnt;
}

bool GameRules::isBlockedBy(const std::vector<Player>& players,
                             const glm::ivec2& cell, PlayerColor movingColor) {
    for (const auto& pl : players) {
        if (pl.color() == movingColor) continue;
        int cnt = 0;
        for (const auto& pc : pl.pieces()) {
            if (pc.isActive() && pc.gridPos() == cell) ++cnt;
        }
        if (cnt >= 2) return true;   // block!
    }
    return false;
}

bool GameRules::canCapture(const Piece& landing, const Piece& target,
                           const std::vector<Player>& players) {
    if (landing.owner() == target.owner()) return false;
    if (!target.isActive()) return false;
    // Safe squares are immune
    if (isSafeSquare4P(target.pathPos())) return false;
    // A block (≥2 pieces of the same colour on that cell) is immune
    if (stackCount(players, target.gridPos(), target.owner()) >= 2) return false;
    return true;
}

// ── Build individual move ─────────────────────────────────────────────────────

std::optional<MoveOption> GameRules::buildMove(
    const std::vector<Player>& players,
    int activePlayerIdx, int pieceIdx, int steps)
{
    const Player& actor = players[static_cast<size_t>(activePlayerIdx)];
    const Piece&  piece = actor.piece(pieceIdx);
    const int     colorIdx = static_cast<int>(actor.color());

    if (piece.isFinished()) return std::nullopt;

    // ── Case 1: Piece in home base – needs exactly 6 to enter ─────────────────
    if (piece.isAtHome()) {
        if (steps != ROLL_FOR_ENTRY) return std::nullopt;
        MoveOption mo;
        mo.pieceIndex  = pieceIdx;
        mo.dieValue    = steps;
        mo.enterBoard  = true;
        // Check if entry square is blocked by an opposing block
        int entryIdx = ENTRY_INDEX_4P[colorIdx];
        const glm::ivec2& entryCell = fourPlayerPath()[static_cast<size_t>(entryIdx)];
        if (isBlockedBy(players, entryCell, actor.color())) return std::nullopt;
        // Check for capture at entry
        for (const auto& pl : players) {
            for (const auto& pc : pl.pieces()) {
                if (pc.gridPos() == entryCell && pc.isActive() &&
                    canCapture(piece, pc, players)) {
                    mo.capture = true;
                }
            }
        }
        return mo;
    }

    // ── Case 2: Piece in home column ──────────────────────────────────────────
    if (piece.inHomeCol()) {
        int newHC = piece.homeColPos() + steps;
        if (newHC == HOME_COL_LENGTH) {
            // Exactly reaching the center
            MoveOption mo;
            mo.pieceIndex  = pieceIdx;
            mo.dieValue    = steps;
            mo.finishes    = true;
            return mo;
        } else if (newHC < HOME_COL_LENGTH) {
            MoveOption mo;
            mo.pieceIndex  = pieceIdx;
            mo.dieValue    = steps;
            return mo;
        }
        // Overshoot – cannot move
        return std::nullopt;
    }

    // ── Case 3: Piece active on main path ─────────────────────────────────────
    int homeEntryIdx = HOME_ENTRY_INDEX_4P[colorIdx];
    int entryPathPos = ENTRY_INDEX_4P[colorIdx];

    // Distance from entry to home entry on the main loop
    constexpr int distToHomeEntry = 50;

    // How many steps has this piece already traveled from its entry?
    int traveled = (piece.pathPos() - entryPathPos + MAIN_PATH_4P) % MAIN_PATH_4P;
    int stepsToHE = distToHomeEntry - traveled;

    bool enterHC = false;
    int newPathPos = -1;
    int newHCPos   = -1;

    if (steps == stepsToHE) {
        // Lands exactly on home-entry – move to HC slot 0
        enterHC  = true;
        newHCPos = 0;
    } else if (steps > stepsToHE) {
        // Would go into home column
        int overflow = steps - stepsToHE;
        if (overflow > HOME_COL_LENGTH) return std::nullopt; // overshoot
        if (overflow == HOME_COL_LENGTH) {
            // Land on center
            MoveOption mo;
            mo.pieceIndex   = pieceIdx;
            mo.dieValue     = steps;
            mo.enterHomeCol = true;
            mo.finishes     = true;
            return mo;
        }
        enterHC  = true;
        newHCPos = overflow;
    } else {
        // Normal main-path movement
        newPathPos = advancePath(piece.pathPos(), steps);
        const glm::ivec2& dest = fourPlayerPath()[static_cast<size_t>(newPathPos)];

        // Blocked by opposing stack?
        if (isBlockedBy(players, dest, actor.color())) return std::nullopt;
    }

    MoveOption mo;
    mo.pieceIndex   = pieceIdx;
    mo.dieValue     = steps;
    mo.enterHomeCol = enterHC;

    if (!enterHC) {
        // Check capture at destination
        const glm::ivec2& dest = fourPlayerPath()[static_cast<size_t>(newPathPos)];
        for (const auto& pl : players) {
            for (const auto& pc : pl.pieces()) {
                if (pc.gridPos() == dest && pc.isActive() &&
                    canCapture(piece, pc, players)) {
                    mo.capture = true;
                }
            }
        }
    }
    return mo;
}

// ── Legal moves ───────────────────────────────────────────────────────────────

std::vector<MoveOption> GameRules::legalMoves(
    const std::vector<Player>& players,
    int activePlayerIdx,
    const DiceResult& dice)
{
    std::vector<MoveOption> moves;
    const int numPieces = PIECES_PER_PLAYER;

    auto tryAdd = [&](int pieceIdx, int steps) {
        auto opt = buildMove(players, activePlayerIdx, pieceIdx, steps);
        if (opt) moves.push_back(*opt);
    };

    if (dice.mode == DiceMode::SingleDie) {
        for (int i = 0; i < numPieces; ++i) tryAdd(i, dice.die1);
    } else {
        // Pair mode: player can use die1, die2, or total
        // Avoid duplicate moves when die1 == die2
        for (int i = 0; i < numPieces; ++i) {
            tryAdd(i, dice.die1);
            if (dice.die2 != dice.die1) tryAdd(i, dice.die2);
            if (dice.total() <= MAIN_PATH_4P) tryAdd(i, dice.total());
        }
    }

    // Deduplicate (same piece + same destination)
    std::sort(moves.begin(), moves.end(), [](const MoveOption& a, const MoveOption& b){
        return a.pieceIndex < b.pieceIndex || (a.pieceIndex == b.pieceIndex && a.dieValue < b.dieValue);
    });
    moves.erase(std::unique(moves.begin(), moves.end(),
        [](const MoveOption& a, const MoveOption& b){
            return a.pieceIndex == b.pieceIndex && a.dieValue == b.dieValue;
        }), moves.end());

    return moves;
}

// ── Apply move ────────────────────────────────────────────────────────────────

bool GameRules::applyMove(
    std::vector<Player>& players,
    int activePlayerIdx,
    const MoveOption& move,
    int& rankCounter)
{
    Player& actor = players[static_cast<size_t>(activePlayerIdx)];
    Piece&  piece = actor.piece(move.pieceIndex);

    const int colorIdx   = static_cast<int>(actor.color());
    const int entryIdx   = ENTRY_INDEX_4P[colorIdx];

    if (move.enterBoard) {
        piece.enterBoard(entryIdx);
    } else if (move.finishes && !move.enterHomeCol) {
        // Already deep in HC, one last step to center
        piece.finishGame();
    } else if (move.enterHomeCol && move.finishes) {
        piece.finishGame();
    } else if (move.enterHomeCol) {
        // Calculate new HC position
        int distToHE = 50;
        int traveled = (piece.pathPos() - entryIdx + MAIN_PATH_4P) % MAIN_PATH_4P;
        int overflow = move.dieValue - (distToHE - traveled);
        piece.enterHomeColumn(overflow > 0 ? overflow : 0);
    } else if (piece.inHomeCol()) {
        int newHC = piece.homeColPos() + move.dieValue;
        if (newHC == HOME_COL_LENGTH) {
            piece.finishGame();
        } else {
            piece.enterHomeColumn(newHC);
        }
    } else {
        int newPos = GameRules::advancePath(piece.pathPos(), move.dieValue);
        piece.moveOnPath(newPos);
    }

    // ── Handle capture ────────────────────────────────────────────────────────
    if (move.capture) {
        const glm::ivec2& destCell = piece.gridPos();
        for (auto& pl : players) {
            if (pl.color() == actor.color()) continue;
            for (auto& pc : pl.pieces()) {
                if (pc.gridPos() == destCell && pc.isActive()) {
                    pc.sendToHomeBase();
                }
            }
        }
    }

    // ── Ranking ───────────────────────────────────────────────────────────────
    if (actor.hasWon() && actor.rank() == 0) {
        actor.setRank(++rankCounter);
    }

    // ── Update stacking offsets ───────────────────────────────────────────────
    // Reset all offsets for current player, then assign fresh ones
    for (auto& pl : players) {
        // Group pieces by grid position
        std::vector<std::pair<glm::ivec2, std::vector<Piece*>>> groups;
        for (auto& pc : pl.pieces()) {
            if (!pc.isActive() && !pc.inHomeCol()) continue;
            bool found = false;
            for (auto& g : groups) {
                if (g.first == pc.gridPos()) {
                    g.second.push_back(&pc);
                    found = true;
                    break;
                }
            }
            if (!found) groups.push_back({pc.gridPos(), {&pc}});
        }
        for (auto& g : groups) {
            for (int k = 0; k < static_cast<int>(g.second.size()); ++k) {
                g.second[static_cast<size_t>(k)]->setStackOffset(0.1f * k);
            }
        }
    }

    // Return true if player earns another roll (rolled 6 or got a double)
    return move.dieValue == ROLL_FOR_ENTRY || move.capture;
}

} // namespace Ludo
