#pragma once
#include "render/GLIncludes.hpp"
#include "core/Game.hpp"
#include "core/GameSave.hpp"
#include "render/Renderer.hpp"
#include "input/InputManager.hpp"
#include "ui/GameUI.hpp"
#include "ui/DebugUI.hpp"
#include <string>
#include <memory>

namespace Ludo {

// Application is the top-level object that owns the window, game,
// renderer and UI. It implements the main loop.

class Application {
public:
    Application();
    ~Application();

    // Non-copyable
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    // Returns false if initialisation failed
    bool init(int width = 1280, int height = 720,
              const std::string& title = "Ludo 3D");

    // Enter the main loop; returns when the window is closed
    void run();

private:
    // ── Main loop steps ───────────────────────────────────────────────────────
    void processInput(float dt);
    void update(float dt);
    void render();

    // ── Game event handlers ───────────────────────────────────────────────────
    void onRollDice();
    void onSelectMove(const MoveOption& mo);
    void onSaveGame();
    void onLoadGame();
    void onQuit();
    void onNewGame();
    void onTogglePause();

    // Pick a piece by clicking on the board (ray-cast into the grid)
    // Returns true if a valid piece highlight was clicked
    bool pickPiece(double mouseX, double mouseY);

    // Rebuild the highlight list from current legal moves
    void rebuildHighlights();

    // ── Members ───────────────────────────────────────────────────────────────
    GLFWwindow*                m_window{nullptr};
    std::unique_ptr<InputManager> m_input;
    Game                       m_game;
    Renderer                   m_renderer;
    GameUI                     m_ui;
    DebugUI                    m_debugUI;

    GameConfig                 m_pendingConfig;
    bool                       m_inMenu{true};
    bool                       m_paused{false};
    bool                       m_running{true};

    // Piece-move animation
    float m_animT{0.f};
    float m_animDuration{0.35f};

    std::vector<HighlightCell> m_highlights;

    std::string m_saveFile{"ludo_save.json"};
    std::string m_statusMsg;
    float       m_statusTimer{0.f};
};

} // namespace Ludo
