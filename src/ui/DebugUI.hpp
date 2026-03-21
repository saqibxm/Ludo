#pragma once
#include "../core/Game.hpp"
#include "../render/Renderer.hpp"

namespace Ludo {

// Debug overlay – only compiled in debug builds (LUDO_DEBUG defined).
// Provides real-time inspection of game state, piece positions and
// rendering parameters via Dear ImGui.

class DebugUI {
public:
    void draw(Game& game, Renderer& renderer);

private:
    bool m_showBoardGrid{false};
    bool m_showPathIndices{false};
    int  m_forceDie{0};      // 0 = no force, 1-6 = forced value
};

} // namespace Ludo
