#include "GameSave.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>

using json = nlohmann::json;

namespace Ludo {

bool GameSave::save(const Game& game, const std::string& filepath,
                    std::string& errorMsg) {
    try {
        json j;
        const GameConfig& cfg = game.config();

        // Config
        j["mode"]      = static_cast<int>(cfg.mode);
        j["diceMode"]  = static_cast<int>(cfg.diceMode);
        j["playerCount"] = game.playerCount();

        json jPlayers = json::array();
        for (int pi = 0; pi < game.playerCount(); ++pi) {
            const Player& p = game.players()[static_cast<size_t>(pi)];
            json jp;
            jp["color"] = static_cast<int>(p.color());
            jp["type"]  = static_cast<int>(p.type());
            jp["name"]  = p.name();
            jp["rank"]  = p.rank();

            json jPieces = json::array();
            for (int k = 0; k < PIECES_PER_PLAYER; ++k) {
                const Piece& pc = p.piece(k);
                json jpc;
                jpc["state"]     = static_cast<int>(pc.state());
                jpc["pathPos"]   = pc.pathPos();
                jpc["homeColPos"]= pc.homeColPos();
                jPieces.push_back(jpc);
            }
            jp["pieces"] = jPieces;
            jPlayers.push_back(jp);
        }
        j["players"]      = jPlayers;
        j["activePlayer"] = game.activePlayer();
        j["gameState"]    = static_cast<int>(game.state());

        std::ofstream ofs(filepath);
        if (!ofs) { errorMsg = "Cannot open file for writing: " + filepath; return false; }
        ofs << j.dump(2);
        return true;
    } catch (const std::exception& e) {
        errorMsg = e.what();
        return false;
    }
}

bool GameSave::load(Game& game, const std::string& filepath,
                    std::string& errorMsg) {
    try {
        std::ifstream ifs(filepath);
        if (!ifs) { errorMsg = "Cannot open file for reading: " + filepath; return false; }

        json j;
        ifs >> j;

        GameConfig cfg;
        cfg.mode     = static_cast<GameMode>(j["mode"].get<int>());
        cfg.diceMode = static_cast<DiceMode>(j["diceMode"].get<int>());
        int pCount   = j["playerCount"].get<int>();

        const auto& jPlayers = j["players"];
        for (int pi = 0; pi < pCount; ++pi) {
            const auto& jp = jPlayers[static_cast<size_t>(pi)];
            cfg.playerTypes[pi] = static_cast<PlayerType>(jp["type"].get<int>());
            cfg.playerNames[pi] = jp["name"].get<std::string>();
        }

        game.newGame(cfg);

        // Restore piece states
        for (int pi = 0; pi < pCount; ++pi) {
            const auto& jp = jPlayers[static_cast<size_t>(pi)];
            Player& p = game.players()[static_cast<size_t>(pi)];
            p.setRank(jp["rank"].get<int>());

            const auto& jPieces = jp["pieces"];
            for (int k = 0; k < PIECES_PER_PLAYER; ++k) {
                const auto& jpc = jPieces[static_cast<size_t>(k)];
                Piece& pc = p.piece(k);
                PieceState st = static_cast<PieceState>(jpc["state"].get<int>());
                int pathPos   = jpc["pathPos"].get<int>();
                int hcPos     = jpc["homeColPos"].get<int>();

                switch (st) {
                    case PieceState::HomeBase:   pc.sendToHomeBase();   break;
                    case PieceState::Active:     pc.enterBoard(0); pc.moveOnPath(pathPos); break;
                    case PieceState::HomeColumn: pc.enterHomeColumn(hcPos); break;
                    case PieceState::Finished:   pc.finishGame();       break;
                }
            }
        }

        return true;
    } catch (const std::exception& e) {
        errorMsg = e.what();
        return false;
    }
}

} // namespace Ludo
