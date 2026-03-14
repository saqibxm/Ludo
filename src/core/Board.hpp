#pragma once
// Board is a utility class that maps the logical 15×15 grid to world-space
// coordinates and provides helpers for rendering the board layout.
// The board data (path definitions, home bases) live in Types.hpp;
// this class groups board-level queries used by the Renderer and GameRules.

#include "Types.hpp"
#include <glm/glm.hpp>
#include <vector>

namespace Ludo {

struct BoardCell {
    glm::ivec2 gridPos;       // (row, col) on 15×15 grid
    PlayerColor zone;         // which player zone this cell belongs to
    bool isSafe;
    bool isHomeColumn;
    bool isCenter;
};

class Board {
public:
    Board();

    // World-space centre of a grid cell (y=0 plane)
    static glm::vec3 cellToWorld(glm::ivec2 gp, float cellSize = 1.3f);

    // Grid position nearest to a world-space point on y=0
    static glm::ivec2 worldToCell(glm::vec3 worldPos, float cellSize = 1.3f);

    // Returns all cells on the board (useful for rendering overlays)
    const std::vector<BoardCell>& cells() const { return m_cells; }

    // Query individual cells
    const BoardCell* cellAt(glm::ivec2 gp) const;

private:
    void buildCells();

    std::vector<BoardCell> m_cells;
};

} // namespace Ludo
