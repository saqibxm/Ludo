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

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    bool init(int width = 1280, int height = 720,
              const std::string& title = "Ludo 3D");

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

    bool pickPiece(double mouseX, double mouseY);
    void rebuildHighlights();

    // Returns the ideal camera yaw so the camera faces the given player's side
    static float playerFacingYaw(PlayerColor c);

    // ── Members ───────────────────────────────────────────────────────────────
    GLFWwindow*                   m_window{nullptr};
    std::unique_ptr<InputManager> m_input;
    Game                          m_game;
    Renderer                      m_renderer;
    GameUI                        m_ui;
    DebugUI                       m_debugUI;

    GameConfig                    m_pendingConfig;
    bool                          m_inMenu{true};
    bool                          m_paused{false};
    bool                          m_running{true};

    // Piece-move animation
    PieceMoveAnim m_pieceAnim;
    float         m_animPieceSpeed{2.4f}; // 1/duration in progress-units per second

    // Elapsed time (for shader animations)
    float m_elapsedTime{0.f};

    // Camera: right-click release reset
    bool  m_rightWasDown{false};
    float m_rightReleaseTimer{0.f};
    static constexpr float CAMERA_RESET_DELAY = 0.55f;  // seconds after release

    std::vector<HighlightCell> m_highlights;
    std::string                m_saveFile{"ludo_save.json"};
    std::string                m_statusMsg;
    float                      m_statusTimer{0.f};
};

} // namespace Ludo
