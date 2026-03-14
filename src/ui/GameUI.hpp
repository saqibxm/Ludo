#pragma once
#include "../core/Game.hpp"
#include "../render/Renderer.hpp"
#include <imgui.h>
#include <string>
#include <vector>
#include <functional>

namespace Ludo {

// The in-game HUD built with Dear ImGui.
// Owns no OpenGL resources – draws purely via ImGui draw lists.

class GameUI {
public:
    // Setup / teardown
    static void init(GLFWwindow* window);
    static void shutdown();

    // Call before rendering ImGui draw calls
    static void newFrame();

    // Draw everything and finalize
    static void render();

    // ── Screens ───────────────────────────────────────────────────────────────

    // Returns true if the user pressed "Start Game" with a config
    bool drawMainMenu(GameConfig& cfg);

    // In-game HUD: roll button, player info, move selection
    // Returns the selected move if player clicked a piece highlight, else empty
    void drawHUD(const Game& game,
                 const std::function<void()>& onRollDice,
                 const std::function<void(const MoveOption&)>& onSelectMove,
                 const std::function<void()>& onSave,
                 const std::function<void()>& onLoad,
                 const std::function<void()>& onQuit);

    // Pause screen
    bool drawPauseMenu(const std::function<void()>& onResume,
                       const std::function<void()>& onSave,
                       const std::function<void()>& onLoad,
                       const std::function<void()>& onQuit);

    // Game over screen
    void drawGameOver(const Game& game,
                      const std::function<void()>& onNewGame,
                      const std::function<void()>& onQuit);

    // Save / load file dialog helper
    std::string drawFileDialog(bool isSave);

private:
    bool m_showSaveDialog{false};
    bool m_showLoadDialog{false};
    char m_savePath[256]{"ludo_save.json"};
};

} // namespace Ludo
