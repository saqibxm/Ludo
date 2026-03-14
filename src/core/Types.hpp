#pragma once
#include <array>
#include <string>
#include <glm/glm.hpp>

namespace Ludo {

// ── Enumerations ──────────────────────────────────────────────────────────────

enum class GameMode {
    FourPlayer,
    SixPlayer
};

enum class DiceMode {
    SingleDie,
    PairOfDice
};

enum class PlayerColor : int {
    Red    = 0,
    Blue   = 1,
    Yellow = 2,
    Green  = 3,
    Purple = 4,   // 6-player only
    Orange = 5,   // 6-player only
    None   = -1
};

enum class PlayerType {
    Human,
    AI
};

enum class PieceState {
    HomeBase,     // Not yet entered the main path
    Active,       // On the main path
    HomeColumn,   // On the home column (safe path to center)
    Finished      // Reached the center – won
};

enum class GameState {
    Menu,
    Playing,
    WaitingForDiceRoll,
    AnimatingDice,
    WaitingForMove,
    AnimatingMove,
    Paused,
    GameOver
};

enum class TurnPhase {
    RollDice,
    SelectPiece,
    Moving
};

// ── Constants ─────────────────────────────────────────────────────────────────

constexpr int MAX_PLAYERS_4P  = 4;
constexpr int MAX_PLAYERS_6P  = 6;
constexpr int PIECES_PER_PLAYER = 4;
constexpr int MAIN_PATH_4P    = 52;   // squares on the outer loop
constexpr int HOME_COL_LENGTH = 6;    // squares in the home column (incl. center)
constexpr int DICE_MAX        = 6;
constexpr int ROLL_FOR_ENTRY  = 6;    // need a 6 to enter the board
constexpr int BOARD_SIZE      = 15;   // 15×15 grid for 4-player

// ── Colours (RGBA) ────────────────────────────────────────────────────────────

inline glm::vec4 playerColor(PlayerColor c) {
    switch (c) {
        case PlayerColor::Red:    return {0.90f, 0.15f, 0.15f, 1.0f};
        case PlayerColor::Blue:   return {0.15f, 0.30f, 0.90f, 1.0f};
        case PlayerColor::Yellow: return {0.95f, 0.85f, 0.10f, 1.0f};
        case PlayerColor::Green:  return {0.10f, 0.75f, 0.20f, 1.0f};
        case PlayerColor::Purple: return {0.65f, 0.10f, 0.85f, 1.0f};
        case PlayerColor::Orange: return {0.95f, 0.50f, 0.10f, 1.0f};
        default:                  return {0.50f, 0.50f, 0.50f, 1.0f};
    }
}

inline std::string playerColorName(PlayerColor c) {
    switch (c) {
        case PlayerColor::Red:    return "Red";
        case PlayerColor::Blue:   return "Blue";
        case PlayerColor::Yellow: return "Yellow";
        case PlayerColor::Green:  return "Green";
        case PlayerColor::Purple: return "Purple";
        case PlayerColor::Orange: return "Orange";
        default:                  return "Unknown";
    }
}

// ── 4-Player board path ───────────────────────────────────────────────────────
// 52 squares on the main loop; stored as (row, col) on a 15×15 grid.

inline const std::array<glm::ivec2, MAIN_PATH_4P>& fourPlayerPath() {
    static const std::array<glm::ivec2, MAIN_PATH_4P> PATH = {{
        // Red section – row 6 going right
        {6,1},{6,2},{6,3},{6,4},{6,5},
        // Up left side of top arm (col 6)
        {5,6},{4,6},{3,6},{2,6},{1,6},{0,6},
        // Across top (home entry for Blue is [11]=(0,7))
        {0,7},{0,8},
        // Blue section – col 8 going down
        {1,8},{2,8},{3,8},{4,8},{5,8},
        // Row 6 right half
        {6,9},{6,10},{6,11},{6,12},{6,13},{6,14},
        // Down right side (home entry for Yellow is [24]=(7,14))
        {7,14},{8,14},
        // Yellow section – row 8 going left
        {8,13},{8,12},{8,11},{8,10},{8,9},
        // Down right side of bottom arm (col 8)
        {9,8},{10,8},{11,8},{12,8},{13,8},{14,8},
        // Across bottom (home entry for Green is [37]=(14,7))
        {14,7},{14,6},
        // Green section – col 6 going up
        {13,6},{12,6},{11,6},{10,6},{9,6},
        // Row 8 left half
        {8,5},{8,4},{8,3},{8,2},{8,1},{8,0},
        // Up left side back to start  (home entry for Red is [50]=(7,0))
        {7,0},{6,0}
    }};
    return PATH;
}

// Player path-entry indices (first square a piece lands on when leaving home)
constexpr int ENTRY_INDEX_4P[MAX_PLAYERS_4P] = { 0, 13, 26, 39 };

// Home-column entry indices (from this path square, turn into home column)
constexpr int HOME_ENTRY_INDEX_4P[MAX_PLAYERS_4P] = { 50, 11, 24, 37 };

// Safe squares (pieces here cannot be captured)
inline bool isSafeSquare4P(int idx) {
    // Player start squares + 4 mid-path stars
    constexpr int SAFE[] = { 0, 8, 13, 21, 26, 34, 39, 47 };
    for (int s : SAFE) if (s == idx) return true;
    return false;
}

// Home-column world positions (row, col) per player
// Index 0 = first HC square, index 5 = center (winning)
inline glm::ivec2 homeColSquare4P(PlayerColor c, int hcIdx) {
    // hcIdx 0..4 are the 5 colored squares; 5 is the shared center (7,7)
    if (hcIdx == 5) return {7, 7};
    switch (c) {
        case PlayerColor::Red:    return {7, 1 + hcIdx};      // (7,1)..(7,5)
        case PlayerColor::Blue:   return {1 + hcIdx, 7};      // (1,7)..(5,7)
        case PlayerColor::Yellow: return {7, 13 - hcIdx};     // (7,13)..(7,9)
        case PlayerColor::Green:  return {13 - hcIdx, 7};     // (13,7)..(9,7)
        default:                  return {7, 7};
    }
}

// Spawn squares for each player (where pieces sit before entering the path)
inline glm::ivec2 homeBaseSpawn4P(PlayerColor c, int pieceIdx) {
    // 2×2 arrangement within each 6×6 corner area
    static const glm::ivec2 SPAWNS[MAX_PLAYERS_4P][PIECES_PER_PLAYER] = {
        {{1,1},{1,3},{3,1},{3,3}},    // Red   – top-left
        {{1,10},{1,12},{3,10},{3,12}}, // Blue  – top-right
        {{10,10},{10,12},{12,10},{12,12}}, // Yellow – bottom-right
        {{10,1},{10,3},{12,1},{12,3}}  // Green  – bottom-left
    };
    return SPAWNS[static_cast<int>(c)][pieceIdx];
}

} // namespace Ludo
