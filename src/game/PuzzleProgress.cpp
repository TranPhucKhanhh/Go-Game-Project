#include <game/Puzzle.h>
#include <JSON/json.hpp>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace {
using json = nlohmann::json;
std::filesystem::path progressPath() {
    return std::filesystem::path(SAVEGAME_DIR) / "puzzles" / "progress.json";
}
}

std::vector<PuzzleProgress> loadPuzzleProgress(const std::vector<PuzzleDefinition>& puzzles, bool& recovered) {
    std::vector<PuzzleProgress> result(puzzles.size());
    recovered = false;
    try {
        auto path = progressPath();
        auto backup = path; backup += ".bak";
        if (!std::filesystem::exists(path) && std::filesystem::exists(backup)) path = backup;
        if (!std::filesystem::exists(path)) return result;
        if (std::filesystem::file_size(path) > 65536) throw std::runtime_error("Oversized progress file");
        std::ifstream input(path); json data; input >> data;
        if (data.at("version") != 1 || !data.at("puzzles").is_object()) throw std::runtime_error("Invalid progress");
        for (std::size_t i = 0; i < puzzles.size(); ++i) {
            if (!data["puzzles"].contains(puzzles[i].id)) continue;
            const auto& entry = data["puzzles"][puzzles[i].id];
            result[i].solved = entry.at("solved").get<bool>();
            result[i].revealed = entry.at("revealed").get<bool>();
        }
    }
    catch (...) { recovered = true; result.assign(puzzles.size(), PuzzleProgress{}); }
    return result;
}

bool savePuzzleProgress(const std::vector<PuzzleDefinition>& puzzles, const std::vector<PuzzleProgress>& progress) {
    namespace fs = std::filesystem;
    if (puzzles.size() != progress.size()) return false;
    try {
        auto path = progressPath(), temporary = path, backup = path;
        temporary += ".tmp"; backup += ".bak";
        fs::create_directories(path.parent_path());
        json data = {{"version",1},{"puzzles",json::object()}};
        for (std::size_t i = 0; i < puzzles.size(); ++i)
            data["puzzles"][puzzles[i].id] = {{"solved",progress[i].solved},{"revealed",progress[i].revealed}};
        { std::ofstream output(temporary); output << data.dump(2) << '\n'; output.close(); if (!output) return false; }
        std::error_code error;
        if (fs::exists(path)) {
            fs::remove(backup, error); error.clear();
            fs::rename(path, backup, error);
            if (error) return false;
        }
        fs::rename(temporary, path, error);
        if (error) { std::error_code restore; if (fs::exists(backup)) fs::rename(backup, path, restore); return false; }
        fs::remove(backup, error);
        return true;
    }
    catch (...) { return false; }
}
