#include "DebugUI.hpp"
#include <imgui.h>

namespace Ludo {

void DebugUI::draw(Game& game, Renderer& renderer) {
#ifdef LUDO_DEBUG
    ImGui::Begin("Debug");

    // ── Game state ────────────────────────────────────────────────────────────
    const char* stateNames[] = {"Menu","Playing","WaitDice","AnimDice",
                                 "WaitMove","AnimMove","Paused","GameOver"};
    int si = static_cast<int>(game.state());
    ImGui::Text("State: %s", (si >= 0 && si < 8) ? stateNames[si] : "?");
    ImGui::Text("Active player: %d", game.activePlayer());
    ImGui::Text("Phase: %s",
        game.turnPhase() == TurnPhase::RollDice ? "RollDice" :
        game.turnPhase() == TurnPhase::SelectPiece ? "SelectPiece" : "Moving");

    const DiceResult& dr = game.lastDiceResult();
    ImGui::Text("Last dice: die1=%d die2=%d", dr.die1, dr.die2);

    ImGui::Separator();

    // ── Players ───────────────────────────────────────────────────────────────
    if (ImGui::CollapsingHeader("Players")) {
        for (int pi = 0; pi < game.playerCount(); ++pi) {
            const Player& p = game.players()[static_cast<size_t>(pi)];
            if (ImGui::TreeNode(p.name().c_str())) {
                ImGui::Text("Color: %s  Type: %s",
                    playerColorName(p.color()).c_str(),
                    p.isHuman() ? "Human" : "AI");
                ImGui::Text("Rank: %d  Finished: %d/4",
                    p.rank(), p.finishedCount());
                for (int k = 0; k < PIECES_PER_PLAYER; ++k) {
                    const Piece& pc = p.piece(k);
                    ImGui::Text("  Piece%d: state=%d path=%d hc=%d grid=(%d,%d)",
                        k, static_cast<int>(pc.state()),
                        pc.pathPos(), pc.homeColPos(),
                        pc.gridPos().x, pc.gridPos().y);
                }
                ImGui::TreePop();
            }
        }
    }

    ImGui::Separator();

    // ── Camera ────────────────────────────────────────────────────────────────
    if (ImGui::CollapsingHeader("Camera")) {
        Camera& cam = renderer.camera();
        float yaw   = cam.yaw();
        float pitch = cam.pitch();
        float dist  = cam.distance();
        if (ImGui::SliderFloat("Yaw",   &yaw,    0.f,   360.f)) cam.setTargetYaw(yaw);
        if (ImGui::SliderFloat("Pitch", &pitch,  10.f,  89.f )) cam.setTargetPitch(pitch);
        if (ImGui::SliderFloat("Dist",  &dist,   5.f,   60.f ))
            const_cast<Camera&>(cam).zoom(dist - cam.distance());
        if (ImGui::Button("Reset Camera")) cam.resetView();
    }

    ImGui::Separator();

    // ── Legal moves ───────────────────────────────────────────────────────────
    if (ImGui::CollapsingHeader("Legal Moves")) {
        for (const auto& mo : game.currentMoves()) {
            ImGui::Text("piece=%d die=%d enter=%d cap=%d fin=%d hc=%d",
                mo.pieceIndex, mo.dieValue,
                (int)mo.enterBoard, (int)mo.capture,
                (int)mo.finishes,   (int)mo.enterHomeCol);
        }
    }

    ImGui::End();
#else
    (void)game;
    (void)renderer;
#endif
}

} // namespace Ludo
