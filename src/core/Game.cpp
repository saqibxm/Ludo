#include "Game.hpp"
#include "../ai/AIController.hpp"
#include <algorithm>
#include <stdexcept>

namespace Ludo {

Game::Game() = default;

void Game::newGame(const GameConfig& cfg) {
    m_config      = cfg;
    m_playerCount = (cfg.mode == GameMode::FourPlayer) ? MAX_PLAYERS_4P : MAX_PLAYERS_6P;

    m_players.clear();
    for (int i = 0; i < m_playerCount; ++i) {
        m_players.emplace_back(
            static_cast<PlayerColor>(i),
            cfg.playerTypes[i],
            cfg.playerNames[i]);
    }

    m_dice = Dice(cfg.diceMode);
    m_activePlayerIdx = 0;
    m_rankCounter     = 0;
    m_consecutiveSixes = 0;
    m_legalMoves.clear();
    m_state = GameState::Playing;
    m_phase = TurnPhase::RollDice;

    if (events.onTurnStart) events.onTurnStart(m_activePlayerIdx);
}

void Game::reset() {
    m_state = GameState::Menu;
    m_players.clear();
    m_legalMoves.clear();
}

// ── State machine update (call every frame) ────────────────────────────────

void Game::update(float dt) {
    if (m_state != GameState::Playing) return;

    // Update dice animation
    m_dice.updateAnimation(dt);

    // AI turn logic
    const Player& active = m_players[static_cast<size_t>(m_activePlayerIdx)];
    if (!active.isAI()) return;

    m_aiThinkTimer += dt;
    if (m_aiThinkTimer < AI_THINK_DELAY) return;
    m_aiThinkTimer = 0.f;

    if (m_phase == TurnPhase::RollDice) {
        rollDice();
    } else if (m_phase == TurnPhase::SelectPiece && !m_dice.animState().rolling) {
        // Let AI pick a move
        if (!m_legalMoves.empty()) {
            MoveOption best = AIController::pickMove(
                m_players, m_activePlayerIdx, m_legalMoves, m_dice.lastResult());
            selectMove(best);
        } else {
            // No moves – forfeit turn
            advanceTurn();
        }
    }
}

// ── Human actions ──────────────────────────────────────────────────────────

bool Game::rollDice() {
    if (m_state != GameState::Playing) return false;
    if (m_phase != TurnPhase::RollDice) return false;

    DiceResult result = m_dice.roll();

    if (events.onDiceRolled) events.onDiceRolled(result);

    // Track consecutive sixes
    if (result.die1 == DICE_MAX) {
        ++m_consecutiveSixes;
    } else {
        m_consecutiveSixes = 0;
    }

    // Three sixes in a row: forfeit the turn (and undo the third six)
    if (m_consecutiveSixes >= 3) {
        m_consecutiveSixes = 0;
        advanceTurn();
        return true;
    }

    m_phase = TurnPhase::SelectPiece;
    computeLegalMoves();

    // If no legal moves exist at all, skip turn automatically
    if (m_legalMoves.empty()) {
        advanceTurn();
    }

    return true;
}

bool Game::selectMove(const MoveOption& mo) {
    if (m_state != GameState::Playing) return false;
    if (m_phase != TurnPhase::SelectPiece) return false;

    // Validate the move is in our computed list
    auto it = std::find_if(m_legalMoves.begin(), m_legalMoves.end(),
        [&](const MoveOption& x) {
            return x.pieceIndex == mo.pieceIndex && x.dieValue == mo.dieValue;
        });
    if (it == m_legalMoves.end()) return false;

    bool captured  = it->capture;
    glm::ivec2 oldPos = m_players[static_cast<size_t>(m_activePlayerIdx)].piece(mo.pieceIndex).gridPos();
    bool extraTurn = GameRules::applyMove(m_players, m_activePlayerIdx, *it, m_rankCounter);
    glm::ivec2 newPos = m_players[static_cast<size_t>(m_activePlayerIdx)].piece(mo.pieceIndex).gridPos();

    if (events.onPieceMoved)
        events.onPieceMoved(m_activePlayerIdx, mo.pieceIndex, oldPos, newPos);

    if (captured && events.onCapture)
        events.onCapture(m_activePlayerIdx, mo.pieceIndex);

    // Check for game over
    if (allFinishedExceptOne()) {
        // Give rank to last remaining player
        for (auto& p : m_players) {
            if (p.rank() == 0) p.setRank(++m_rankCounter);
        }
        m_state = GameState::GameOver;
        if (events.onGameOver) events.onGameOver();
        return true;
    }

    // Check if active player just finished
    if (m_players[static_cast<size_t>(m_activePlayerIdx)].hasWon()) {
        if (events.onPlayerFinished)
            events.onPlayerFinished(m_activePlayerIdx,
                m_players[static_cast<size_t>(m_activePlayerIdx)].rank());
        // Their turn is over; skip them in future turns
        advanceTurn();
        return true;
    }

    if (extraTurn) {
        // Roll again
        m_phase = TurnPhase::RollDice;
        m_consecutiveSixes = (it->dieValue == DICE_MAX) ? m_consecutiveSixes : 0;
    } else {
        advanceTurn();
    }

    return true;
}

// ── Private helpers ─────────────────────────────────────────────────────────

void Game::computeLegalMoves() {
    m_legalMoves = GameRules::legalMoves(m_players, m_activePlayerIdx, m_dice.lastResult());
}

void Game::advanceTurn() {
    m_consecutiveSixes = 0;
    skipToNextActiveTurn();
    m_phase = TurnPhase::RollDice;
    if (events.onTurnStart) events.onTurnStart(m_activePlayerIdx);
}

void Game::skipToNextActiveTurn() {
    int attempts = m_playerCount;
    do {
        m_activePlayerIdx = (m_activePlayerIdx + 1) % m_playerCount;
        --attempts;
    } while (attempts > 0 && m_players[static_cast<size_t>(m_activePlayerIdx)].hasWon());
}

bool Game::allFinishedExceptOne() const {
    int unfinished = 0;
    for (const auto& p : m_players) {
        if (!p.hasWon()) ++unfinished;
    }
    return unfinished <= 1;
}

} // namespace Ludo
