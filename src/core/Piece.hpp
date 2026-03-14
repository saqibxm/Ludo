#pragma once
#include "Types.hpp"
#include <glm/glm.hpp>

namespace Ludo {

class Piece {
public:
    Piece(PlayerColor owner, int index);

    // ── Accessors ─────────────────────────────────────────────────────────────
    PlayerColor  owner()      const { return m_owner; }
    int          index()      const { return m_index; }
    PieceState   state()      const { return m_state; }
    int          pathPos()    const { return m_pathPos; }   // 0-51 on main loop
    int          homeColPos() const { return m_homeColPos;} // 0-5 in home column
    bool         isFinished() const { return m_state == PieceState::Finished; }
    bool         isAtHome()   const { return m_state == PieceState::HomeBase; }
    bool         isActive()   const { return m_state == PieceState::Active; }
    bool         inHomeCol()  const { return m_state == PieceState::HomeColumn; }

    // World position on the grid (row, col)
    glm::ivec2   gridPos()    const { return m_gridPos; }

    // ── Mutators ──────────────────────────────────────────────────────────────
    void sendToHomeBase();
    void enterBoard(int entryIndex);          // Move to entry square
    void moveOnPath(int newPathPos);          // Move to path index (0-51)
    void enterHomeColumn(int hcPos);          // Move into home column
    void finishGame();                        // Mark as finished

    // Stacking: visual Y offset when multiple pieces share a cell
    float stackOffset()               const { return m_stackOffset; }
    void  setStackOffset(float offset)      { m_stackOffset = offset; }

private:
    void updateGridPos();

    PlayerColor m_owner;
    int         m_index;         // 0-3 within the player's set
    PieceState  m_state;
    int         m_pathPos;       // main loop index 0-51
    int         m_homeColPos;    // 0-5 (5 = center = finished)
    glm::ivec2  m_gridPos;       // current grid square
    float       m_stackOffset{0.f};
};

} // namespace Ludo
