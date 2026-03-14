#include "Player.hpp"
#include <algorithm>

namespace Ludo {

Player::Player(PlayerColor color, PlayerType type, std::string name)
    : m_color(color), m_type(type), m_name(std::move(name))
{
    m_pieces.reserve(PIECES_PER_PLAYER);
    for (int i = 0; i < PIECES_PER_PLAYER; ++i) {
        m_pieces.emplace_back(color, i);
    }
}

int Player::finishedCount() const {
    int count = 0;
    for (const auto& p : m_pieces) {
        if (p.isFinished()) ++count;
    }
    return count;
}

bool Player::hasActivePieces() const {
    return std::any_of(m_pieces.begin(), m_pieces.end(),
        [](const Piece& p) { return p.isActive() || p.inHomeCol(); });
}

bool Player::hasHomeBasePieces() const {
    return std::any_of(m_pieces.begin(), m_pieces.end(),
        [](const Piece& p) { return p.isAtHome(); });
}

} // namespace Ludo
