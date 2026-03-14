#pragma once
#include "../core/Game.hpp"
#include <string>

namespace Ludo {

// Serialise / deserialise a Game snapshot to/from a JSON file.
// The file format is a simple JSON object with all mutable game state.

class GameSave {
public:
    // Returns true on success. On failure sets errorMsg.
    static bool save(const Game& game, const std::string& filepath,
                     std::string& errorMsg);

    static bool load(Game& game, const std::string& filepath,
                     std::string& errorMsg);
};

} // namespace Ludo
