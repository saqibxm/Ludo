#include "Piece.hpp"
#include <stdexcept>

namespace Ludo {

Piece::Piece(PlayerColor owner, int index)
    : m_owner(owner), m_index(index),
      m_state(PieceState::HomeBase),
      m_pathPos(-1), m_homeColPos(-1)
{
    m_gridPos = homeBaseSpawn4P(owner, index);
}

void Piece::sendToHomeBase() {
    m_state      = PieceState::HomeBase;
    m_pathPos    = -1;
    m_homeColPos = -1;
    m_gridPos    = homeBaseSpawn4P(m_owner, m_index);
    m_stackOffset = 0.f;
}

void Piece::enterBoard(int entryIndex) {
    m_state   = PieceState::Active;
    m_pathPos = entryIndex;
    updateGridPos();
}

void Piece::moveOnPath(int newPathPos) {
    m_pathPos = newPathPos;
    updateGridPos();
}

void Piece::enterHomeColumn(int hcPos) {
    m_state      = PieceState::HomeColumn;
    m_homeColPos = hcPos;
    m_gridPos    = homeColSquare4P(m_owner, hcPos);
}

void Piece::finishGame() {
    m_state      = PieceState::Finished;
    m_homeColPos = HOME_COL_LENGTH; // center
    m_gridPos    = {7, 7};
}

void Piece::updateGridPos() {
    const auto& path = fourPlayerPath();
    if (m_pathPos >= 0 && m_pathPos < static_cast<int>(path.size())) {
        m_gridPos = path[static_cast<size_t>(m_pathPos)];
    }
}

} // namespace Ludo
