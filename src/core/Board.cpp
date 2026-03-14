#include "Board.hpp"
#include <cmath>

namespace Ludo {

Board::Board() {
    buildCells();
}

glm::vec3 Board::cellToWorld(glm::ivec2 gp, float cellSize) {
    float cx = (gp.y - 7) * cellSize;
    float cz = (gp.x - 7) * cellSize;
    return {cx, 0.f, cz};
}

glm::ivec2 Board::worldToCell(glm::vec3 worldPos, float cellSize) {
    int col = static_cast<int>(std::floor(worldPos.x / cellSize + 7.5f));
    int row = static_cast<int>(std::floor(worldPos.z / cellSize + 7.5f));
    return {row, col};
}

const BoardCell* Board::cellAt(glm::ivec2 gp) const {
    for (const auto& c : m_cells) {
        if (c.gridPos == gp) return &c;
    }
    return nullptr;
}

void Board::buildCells() {
    m_cells.reserve(BOARD_SIZE * BOARD_SIZE);

    // Determine zones from corner areas
    auto zoneOf = [](int row, int col) -> PlayerColor {
        if (row < 6 && col < 6)   return PlayerColor::Red;
        if (row < 6 && col > 8)   return PlayerColor::Blue;
        if (row > 8 && col > 8)   return PlayerColor::Yellow;
        if (row > 8 && col < 6)   return PlayerColor::Green;
        return PlayerColor::None;
    };

    // Build safe-square lookup
    const auto& path = fourPlayerPath();
    auto isSafeIdx = [](int idx) { return isSafeSquare4P(idx); };

    // Build path-position lookup
    std::vector<std::pair<glm::ivec2,int>> pathMap;
    for (int i = 0; i < MAIN_PATH_4P; ++i)
        pathMap.push_back({path[static_cast<size_t>(i)], i});

    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            BoardCell c;
            c.gridPos   = {row, col};
            c.zone      = zoneOf(row, col);
            c.isCenter  = (row == 7 && col == 7);
            c.isSafe    = false;
            c.isHomeColumn = false;

            // Check if on the main path
            for (auto& [gp, idx] : pathMap) {
                if (gp == c.gridPos) {
                    c.isSafe = isSafeIdx(idx);
                    break;
                }
            }

            // Home columns
            if (row == 7 && col >= 1 && col <= 5) c.isHomeColumn = true;  // Red
            if (col == 7 && row >= 1 && row <= 5) c.isHomeColumn = true;  // Blue
            if (row == 7 && col >= 9 && col <= 13)c.isHomeColumn = true;  // Yellow
            if (col == 7 && row >= 9 && row <= 13)c.isHomeColumn = true;  // Green

            m_cells.push_back(c);
        }
    }
}

} // namespace Ludo
