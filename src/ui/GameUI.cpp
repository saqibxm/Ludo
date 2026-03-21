#include "GameUI.hpp"
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <cstring>
#include <algorithm>

namespace Ludo {

void GameUI::init(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Dark, rich style reminiscent of chess-game UIs
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding   = 8.f;
    style.FrameRounding    = 6.f;
    style.GrabRounding     = 4.f;
    style.ScrollbarRounding= 6.f;
    style.WindowPadding    = {14.f, 14.f};
    style.FramePadding     = {10.f,  6.f};
    style.ItemSpacing      = {10.f,  8.f};

    // Accent colours: warm amber tones
    ImVec4* c = style.Colors;
    c[ImGuiCol_WindowBg]       = {0.10f, 0.10f, 0.12f, 0.92f};
    c[ImGuiCol_TitleBg]        = {0.15f, 0.10f, 0.05f, 1.00f};
    c[ImGuiCol_TitleBgActive]  = {0.25f, 0.18f, 0.08f, 1.00f};
    c[ImGuiCol_Button]         = {0.35f, 0.25f, 0.05f, 0.85f};
    c[ImGuiCol_ButtonHovered]  = {0.55f, 0.40f, 0.10f, 1.00f};
    c[ImGuiCol_ButtonActive]   = {0.70f, 0.50f, 0.10f, 1.00f};
    c[ImGuiCol_Header]         = {0.35f, 0.25f, 0.05f, 0.80f};
    c[ImGuiCol_HeaderHovered]  = {0.55f, 0.40f, 0.10f, 0.90f};
    c[ImGuiCol_FrameBg]        = {0.20f, 0.20f, 0.25f, 1.00f};
    c[ImGuiCol_SliderGrab]     = {0.70f, 0.50f, 0.10f, 1.00f};
    c[ImGuiCol_CheckMark]      = {0.80f, 0.60f, 0.15f, 1.00f};

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

void GameUI::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void GameUI::newFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void GameUI::render() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// ── Main menu ──────────────────────────────────────────────────────────────

bool GameUI::drawMainMenu(GameConfig& cfg) {
    bool started = false;
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos({io.DisplaySize.x*0.5f, io.DisplaySize.y*0.5f},
                             ImGuiCond_Always, {0.5f, 0.5f});
    ImGui::SetNextWindowSize({520, 0}, ImGuiCond_Always);

    ImGui::Begin("##MainMenu", nullptr,
                 ImGuiWindowFlags_NoTitleBar |
                 ImGuiWindowFlags_NoResize   |
                 ImGuiWindowFlags_NoMove);

    // Title
    ImGui::SetWindowFontScale(1.8f);
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - ImGui::CalcTextSize("LUDO 3D").x) * 0.5f);
    ImGui::TextColored({0.95f,0.75f,0.10f,1.f}, "LUDO 3D");
    ImGui::SetWindowFontScale(1.f);
    ImGui::Separator();
    ImGui::Spacing();

    // Game mode
    const char* modes[] = {"4 Players", "6 Players"};
    int modeIdx = (cfg.mode == GameMode::SixPlayer) ? 1 : 0;
    ImGui::Text("Game Mode:");
    if (ImGui::Combo("##mode", &modeIdx, modes, 2))
        cfg.mode = (modeIdx == 1) ? GameMode::SixPlayer : GameMode::FourPlayer;

    // Dice mode
    const char* diceModes[] = {"Single Die", "Pair of Dice"};
    int diceIdx = (cfg.diceMode == DiceMode::PairOfDice) ? 1 : 0;
    ImGui::Text("Dice:");
    if (ImGui::Combo("##dice", &diceIdx, diceModes, 2))
        cfg.diceMode = (diceIdx == 1) ? DiceMode::PairOfDice : DiceMode::SingleDie;

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    int numPlayers = (cfg.mode == GameMode::SixPlayer) ? MAX_PLAYERS_6P : MAX_PLAYERS_4P;

    // Player configuration
    const char* ptypes[] = {"Human", "CPU"};
    static const char* colors[] = {"Red","Blue","Yellow","Green","Purple","Orange"};

    for (int i = 0; i < numPlayers; ++i) {
        ImGui::PushID(i);
        glm::vec4 col = playerColor(static_cast<PlayerColor>(i));
        ImGui::ColorButton("##col", {col.r,col.g,col.b,col.a},
                           ImGuiColorEditFlags_NoTooltip, {14,14});
        ImGui::SameLine();
        ImGui::Text("%-7s", colors[i]);
        ImGui::SameLine();
        int t = (cfg.playerTypes[i] == PlayerType::AI) ? 1 : 0;
        if (ImGui::Combo("##type", &t, ptypes, 2))
            cfg.playerTypes[i] = (t == 1) ? PlayerType::AI : PlayerType::Human;
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120.f);
        ImGui::InputText("##name", cfg.playerNames[i].data(), 32);
        ImGui::PopID();
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    float btnW = 180.f;
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - btnW) * 0.5f);
    if (ImGui::Button("Start Game", {btnW, 40.f}))
        started = true;

    ImGui::End();
    return started;
}

// ── HUD ────────────────────────────────────────────────────────────────────

void GameUI::drawHUD(const Game& game,
                     const std::function<void()>& onRollDice,
                     const std::function<void(const MoveOption&)>& onSelectMove,
                     const std::function<void()>& onSave,
                     const std::function<void()>& onLoad,
                     const std::function<void()>& onQuit)
{
    // ── Top bar: active player info ──────────────────────────────────────────
    ImGui::SetNextWindowPos({10, 10}, ImGuiCond_Always);
    ImGui::SetNextWindowSize({280, 0}, ImGuiCond_Always);
    ImGui::Begin("##HUD_Top", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);

    if (game.state() == GameState::Playing || game.state() == GameState::WaitingForDiceRoll) {
        const Player& act = game.players()[static_cast<size_t>(game.activePlayer())];
        glm::vec4 col = playerColor(act.color());
        ImGui::ColorButton("##pc", {col.r,col.g,col.b,col.a},
                           ImGuiColorEditFlags_NoTooltip, {16,16});
        ImGui::SameLine();
        ImGui::Text("%s's turn", act.name().c_str());

        const DiceResult& dr = game.lastDiceResult();
        if (dr.die1 > 0) {
            if (dr.mode == DiceMode::SingleDie)
                ImGui::Text("Rolled: %d", dr.die1);
            else
                ImGui::Text("Rolled: %d + %d = %d", dr.die1, dr.die2, dr.total());
        }
    }

    ImGui::Spacing();

    // Roll button
    bool canRoll = (game.state() == GameState::Playing &&
                    game.turnPhase() == TurnPhase::RollDice &&
                    !game.players()[static_cast<size_t>(game.activePlayer())].isAI() &&
                    !game.dice().animState().rolling);
    if (!canRoll) ImGui::BeginDisabled();
    if (ImGui::Button("Roll Dice", {120, 35})) onRollDice();
    if (!canRoll) ImGui::EndDisabled();

    ImGui::End();

    // ── Move list ─────────────────────────────────────────────────────────────
    if (game.turnPhase() == TurnPhase::SelectPiece &&
        !game.currentMoves().empty() &&
        !game.players()[static_cast<size_t>(game.activePlayer())].isAI())
    {
        ImGuiIO& io = ImGui::GetIO();
        ImGui::SetNextWindowPos({10, io.DisplaySize.y - 200.f}, ImGuiCond_Always);
        ImGui::SetNextWindowSize({280, 180}, ImGuiCond_Always);
        ImGui::Begin("##MoveList", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove);

        ImGui::Text("Select a move:");
        ImGui::Separator();
        for (const auto& mo : game.currentMoves()) {
            const Player& act = game.players()[static_cast<size_t>(game.activePlayer())];
            const Piece& pc   = act.piece(mo.pieceIndex);
            char label[128];
            const char* kind =
                mo.finishes    ? " [FINISH]" :
                mo.capture     ? " [CAPTURE]":
                mo.enterBoard  ? " [ENTER]"  :
                mo.enterHomeCol? " [HC]"     : "";
            snprintf(label, sizeof(label), "Piece %d  +%d%s",
                     mo.pieceIndex+1, mo.dieValue, kind);
            ImGui::PushID(mo.pieceIndex * 10 + mo.dieValue);
            if (ImGui::Button(label, {240, 0})) onSelectMove(mo);
            ImGui::PopID();
        }
        ImGui::End();
    }

    // ── Scoreboard ────────────────────────────────────────────────────────────
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos({io.DisplaySize.x - 200.f, 10.f}, ImGuiCond_Always);
    ImGui::SetNextWindowSize({185, 0}, ImGuiCond_Always);
    ImGui::Begin("##Score", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::Text("Scoreboard");
    ImGui::Separator();
    for (int i = 0; i < game.playerCount(); ++i) {
        const Player& p = game.players()[static_cast<size_t>(i)];
        glm::vec4 c = playerColor(p.color());
        ImGui::ColorButton("##sc", {c.r,c.g,c.b,c.a},
                           ImGuiColorEditFlags_NoTooltip, {12,12});
        ImGui::SameLine();
        int finished = p.finishedCount();
        ImGui::Text("%-8s %d/4", p.name().c_str(), finished);
        if (p.hasWon()) {
            ImGui::SameLine();
            ImGui::TextColored({0.9f,0.8f,0.1f,1.f}, "#%d", p.rank());
        }
    }
    ImGui::Spacing();
    ImGui::Separator();
    if (ImGui::Button("Save")) onSave();
    ImGui::SameLine();
    if (ImGui::Button("Load")) onLoad();
    ImGui::SameLine();
    if (ImGui::Button("Quit")) onQuit();
    ImGui::End();

    // ── Save/Load dialogs ─────────────────────────────────────────────────────
    if (m_showSaveDialog || m_showLoadDialog) {
        const char* title = m_showSaveDialog ? "Save Game" : "Load Game";
        ImGui::SetNextWindowPos({io.DisplaySize.x*0.5f, io.DisplaySize.y*0.5f},
                                 ImGuiCond_Always, {0.5f,0.5f});
        ImGui::Begin(title, nullptr,
                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::InputText("File", m_savePath, sizeof(m_savePath));
        if (ImGui::Button(m_showSaveDialog ? "Save" : "Load")) {
            if (m_showSaveDialog) onSave();
            else                  onLoad();
            m_showSaveDialog = m_showLoadDialog = false;
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) m_showSaveDialog = m_showLoadDialog = false;
        ImGui::End();
    }
}

// ── Game over ─────────────────────────────────────────────────────────────

void GameUI::drawGameOver(const Game& game,
                          const std::function<void()>& onNewGame,
                          const std::function<void()>& onQuit)
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos({io.DisplaySize.x*0.5f, io.DisplaySize.y*0.5f},
                             ImGuiCond_Always, {0.5f,0.5f});
    ImGui::SetNextWindowSize({400, 0}, ImGuiCond_Always);
    ImGui::Begin("##GameOver", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove);

    ImGui::SetWindowFontScale(1.6f);
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - ImGui::CalcTextSize("Game Over!").x) * 0.5f);
    ImGui::TextColored({0.95f,0.80f,0.10f,1.f}, "Game Over!");
    ImGui::SetWindowFontScale(1.f);
    ImGui::Separator();
    ImGui::Spacing();

    // Sorted by rank
    std::vector<const Player*> sorted;
    for (const auto& p : game.players()) sorted.push_back(&p);
    std::sort(sorted.begin(), sorted.end(),
              [](const Player* a, const Player* b){ return a->rank() < b->rank(); });

    ImGui::Text("Final Rankings:");
    for (const auto* p : sorted) {
        if (p->rank() == 0) continue;
        glm::vec4 c = playerColor(p->color());
        ImGui::ColorButton("##gc", {c.r,c.g,c.b,c.a},
                           ImGuiColorEditFlags_NoTooltip, {14,14});
        ImGui::SameLine();
        const char* medal = "  ";
        if      (p->rank() == 1) medal = "[1st]";
        else if (p->rank() == 2) medal = "[2nd]";
        else if (p->rank() == 3) medal = "[3rd]";
        ImGui::Text("%s #%d  %s", medal, p->rank(), p->name().c_str());
    }

    ImGui::Spacing();
    float btnW = 150.f;
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - btnW*2.f - 10.f)*0.5f);
    if (ImGui::Button("New Game", {btnW, 35})) onNewGame();
    ImGui::SameLine();
    if (ImGui::Button("Quit",     {btnW, 35})) onQuit();
    ImGui::End();
}

bool GameUI::drawPauseMenu(const std::function<void()>& onResume,
                           const std::function<void()>& onSave,
                           const std::function<void()>& onLoad,
                           const std::function<void()>& onQuit)
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos({io.DisplaySize.x*0.5f, io.DisplaySize.y*0.5f},
                             ImGuiCond_Always, {0.5f,0.5f});
    ImGui::SetNextWindowSize({280, 0}, ImGuiCond_Always);
    ImGui::Begin("Paused", nullptr,
                 ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    float bw = 220.f;
    auto center = [&]{ ImGui::SetCursorPosX((ImGui::GetWindowWidth()-bw)*0.5f); };

    center(); if (ImGui::Button("Resume",   {bw,40})) { ImGui::End(); onResume(); return false; }
    center(); if (ImGui::Button("Save",     {bw,40})) onSave();
    center(); if (ImGui::Button("Load",     {bw,40})) onLoad();
    center(); if (ImGui::Button("Quit",     {bw,40})) { ImGui::End(); onQuit(); return false; }
    ImGui::End();
    return true;
}

std::string GameUI::drawFileDialog(bool /*isSave*/) {
    return std::string(m_savePath);
}

} // namespace Ludo
