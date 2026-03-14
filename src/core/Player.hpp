#pragma once
#include "Types.hpp"
#include "Piece.hpp"
#include <vector>
#include <string>

namespace Ludo {

class Player {
public:
    Player(PlayerColor color, PlayerType type, std::string name);

    // ── Accessors ─────────────────────────────────────────────────────────────
    PlayerColor        color()        const { return m_color; }
    PlayerType         type()         const { return m_type; }
    const std::string& name()         const { return m_name; }
    bool               isHuman()      const { return m_type == PlayerType::Human; }
    bool               isAI()         const { return m_type == PlayerType::AI; }

    const std::vector<Piece>& pieces() const { return m_pieces; }
          std::vector<Piece>& pieces()       { return m_pieces; }

    Piece&       piece(int i)        { return m_pieces[static_cast<size_t>(i)]; }
    const Piece& piece(int i) const  { return m_pieces[static_cast<size_t>(i)]; }

    int  finishedCount() const;
    bool hasWon()        const { return finishedCount() == PIECES_PER_PLAYER; }
    bool hasActivePieces()  const;
    bool hasHomeBasePieces() const;

    // Ranking (set when the player finishes)
    int  rank()          const { return m_rank; }
    void setRank(int r)        { m_rank = r; }

    // Consecutive-six counter (three sixes in a row = forfeit turn)
    int  consecutiveSixes()  const { return m_consecutiveSixes; }
    void resetConsecutiveSixes()   { m_consecutiveSixes = 0; }
    void addConsecutiveSix()       { ++m_consecutiveSixes; }

private:
    PlayerColor       m_color;
    PlayerType        m_type;
    std::string       m_name;
    std::vector<Piece> m_pieces;
    int               m_rank{0};
    int               m_consecutiveSixes{0};
};

} // namespace Ludo
