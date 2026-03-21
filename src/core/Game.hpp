#pragma once
#include "Types.hpp"
#include "Player.hpp"
#include "Dice.hpp"
#include "GameRules.hpp"
#include <vector>
#include <functional>
#include <string>

namespace Ludo {

// Observer / event callbacks (View hooks into these)
struct GameEvents {
    std::function<void(int playerIdx)>          onTurnStart;
    std::function<void(DiceResult)>             onDiceRolled;
    std::function<void(int playerIdx, int pieceIdx, glm::ivec2 fromGrid, glm::ivec2 toGrid)> onPieceMoved;
    std::function<void(int capturer, int victim)>    onCapture;
    std::function<void(int playerIdx, int rank)>     onPlayerFinished;
    std::function<void()>                       onGameOver;
};

struct GameConfig {
    GameMode   mode       = GameMode::FourPlayer;
    DiceMode   diceMode   = DiceMode::SingleDie;
    // For each slot: type (human / AI) + display name
    PlayerType playerTypes[MAX_PLAYERS_6P] = {
        PlayerType::Human,
        PlayerType::AI,
        PlayerType::AI,
        PlayerType::AI,
        PlayerType::AI,
        PlayerType::AI
    };
    std::string playerNames[MAX_PLAYERS_6P] = {
        "Player 1","CPU 2","CPU 3","CPU 4","CPU 5","CPU 6"
    };
};

class Game {
public:
    Game();

    // ── Lifecycle ─────────────────────────────────────────────────────────────
    void newGame(const GameConfig& cfg);
    void reset();

    // ── State machine ─────────────────────────────────────────────────────────
    void update(float dt);           // drive AI + animations

    // ── Human player actions ──────────────────────────────────────────────────
    bool rollDice();                 // returns false if not in right state
    bool selectMove(const MoveOption& mo); // returns false if invalid

    // ── Queries ───────────────────────────────────────────────────────────────
    GameState              state()         const { return m_state; }
    TurnPhase              turnPhase()     const { return m_phase; }
    int                    activePlayer()  const { return m_activePlayerIdx; }
    const DiceResult&      lastDiceResult()const { return m_dice.lastResult(); }
    const Dice&            dice()          const { return m_dice; }
          Dice&            dice()                { return m_dice; }

    const std::vector<Player>& players()  const { return m_players; }
          std::vector<Player>& players()        { return m_players; }

    const std::vector<MoveOption>& currentMoves() const { return m_legalMoves; }
    bool  isGameOver() const { return m_state == GameState::GameOver; }
    int   playerCount() const { return m_playerCount; }

    GameConfig             config()        const { return m_config; }

    // ── Event hooks ───────────────────────────────────────────────────────────
    GameEvents events;

private:
    void advanceTurn();
    void computeLegalMoves();
    void skipToNextActiveTurn();
    bool allFinishedExceptOne() const;

    GameState  m_state{GameState::Menu};
    TurnPhase  m_phase{TurnPhase::RollDice};
    int        m_activePlayerIdx{0};
    int        m_playerCount{4};
    int        m_rankCounter{0};

    std::vector<Player>     m_players;
    std::vector<MoveOption> m_legalMoves;
    Dice                    m_dice{DiceMode::SingleDie};
    GameConfig              m_config;

    // Consecutive-sixes tracking
    int m_consecutiveSixes{0};

    // AI think timer
    float m_aiThinkTimer{0.f};
    static constexpr float AI_THINK_DELAY = 0.8f;
};

} // namespace Ludo
