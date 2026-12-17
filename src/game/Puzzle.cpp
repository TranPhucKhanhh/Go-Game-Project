#include <game/Puzzle.h>
#include <JSON/json.hpp>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace {
using json = nlohmann::json;
bool sameMove(const Move& a, const Move& b) {
    return a.x == b.x && a.y == b.y && a.player == b.player && a.pass == b.pass;
}

bool apply(Board& board, const Move& move, std::string& error) {
    Board candidate = board;
    std::vector<Cell> captures;
    MoveVerdict verdict = MoveVerdict::Invalid;
    if (!candidate.validateMove(move, candidate, captures, verdict)) {
        error = verdict == MoveVerdict::Suicide ? "Suicide is not allowed.\nChoose another intersection."
            : "Choose an empty intersection.";
        return false;
    }
    for (const auto& cell : captures) candidate[cell.x][cell.y] = CellState::Empty;
    board = std::move(candidate);
    return true;
}

bool goalReached(const PuzzleDefinition& puzzle, const Board& board) {
    const Cell first = puzzle.targets.front();
    if (puzzle.goal == "capture") {
        return std::all_of(puzzle.targets.begin(), puzzle.targets.end(), [&](const Cell& c) {
            return board[c.x][c.y] != CellState::White;
        });
    }
    if (board[first.x][first.y] != CellState::Black) return false;
    const auto group = board.inspectGroup(first.x, first.y);
    if (puzzle.goal == "escape") return static_cast<int>(group.liberties.size()) >= puzzle.minimum;
    if (puzzle.goal == "capture_escape") {
        int captured = 0;
        for (int x = 0; x < board.size(); ++x)
            for (int y = 0; y < board.size(); ++y)
                if (puzzle.initial[x][y] == CellState::White && board[x][y] != CellState::White) ++captured;
        return captured >= puzzle.minimum && group.liberties.size() >= 2;
    }
    if (puzzle.goal == "connect") {
        return std::all_of(puzzle.targets.begin(), puzzle.targets.end(), [&](const Cell& c) {
            return std::any_of(group.stones.begin(), group.stones.end(), [&](const Cell& stone) {
                return stone.x == c.x && stone.y == c.y;
            });
        });
    }
    if (puzzle.goal == "two_eyes") {
        // Count separate empty regions bordered entirely by this target group.
        std::vector<std::vector<bool>> member(9, std::vector<bool>(9, false));
        std::vector<std::vector<bool>> seen(9, std::vector<bool>(9, false));
        for (const auto& stone : group.stones) member[stone.x][stone.y] = true;
        int eyes = 0;
        for (const auto& liberty : group.liberties) {
            if (seen[liberty.x][liberty.y]) continue;
            std::vector<Cell> region{liberty};
            seen[liberty.x][liberty.y] = true;
            bool enclosed = true;
            for (std::size_t i = 0; i < region.size(); ++i) {
                for (const auto delta : { Cell(1,0,CellState::Empty), Cell(-1,0,CellState::Empty),
                    Cell(0,1,CellState::Empty), Cell(0,-1,CellState::Empty) }) {
                    int x = region[i].x + delta.x, y = region[i].y + delta.y;
                    if (x < 0 || y < 0 || x >= 9 || y >= 9) continue;
                    if (board[x][y] == CellState::Empty) {
                        if (!seen[x][y]) { seen[x][y] = true; region.emplace_back(x,y,CellState::Empty); }
                    }
                    else if (!member[x][y]) enclosed = false;
                }
            }
            if (enclosed) ++eyes;
        }
        return eyes >= 2;
    }
    return false;
}

std::vector<const std::vector<Move>*> matchingLines(const PuzzleDefinition& puzzle, const std::vector<Move>& prefix) {
    std::vector<const std::vector<Move>*> result;
    for (const auto& line : puzzle.solutions)
        if (line.size() >= prefix.size() && std::equal(prefix.begin(), prefix.end(), line.begin(), sameMove))
            result.push_back(&line);
    return result;
}

Cell point(const json& value, CellState color) {
    if (!value.is_array() || value.size() != 2 || !value[0].is_number_integer() || !value[1].is_number_integer())
        throw std::runtime_error("Invalid puzzle point");
    const int x = value[0], y = value[1];
    if (x < 0 || y < 0 || x >= 9 || y >= 9) throw std::runtime_error("Puzzle point outside 9x9 board");
    return Cell(x, y, color);
}


}

std::vector<PuzzleDefinition> loadBeginnerPuzzles() {
    std::ifstream stream(std::filesystem::path(ASSET_DIR) / "puzzles" / "beginner.json");
    if (!stream) throw std::runtime_error("Puzzle collection is unavailable");
    json data; stream >> data;
    if (data.at("version") != 1 || data.at("puzzles").size() != 6) throw std::runtime_error("Invalid puzzle collection");
    std::vector<PuzzleDefinition> result;
    for (const auto& entry : data.at("puzzles")) {
        PuzzleDefinition puzzle;
        puzzle.id = entry.at("id"); puzzle.title = entry.at("title"); puzzle.topic = entry.at("topic");
        puzzle.objective = entry.at("objective"); puzzle.explanation = entry.at("explanation");
        puzzle.reference = entry.at("reference"); puzzle.reference_section = entry.at("reference_section");
        puzzle.goal = entry.at("goal"); puzzle.minimum = entry.value("minimum", 1);
        if (puzzle.id.empty() || std::any_of(result.begin(), result.end(), [&](const PuzzleDefinition& p) { return p.id == puzzle.id; }))
            throw std::runtime_error("Duplicate puzzle ID");
        for (const auto& field : { std::string("black"), std::string("white") }) {
            auto color = field == "black" ? CellState::Black : CellState::White;
            for (const auto& value : entry.at(field)) {
                Cell cell = point(value, color);
                if (puzzle.initial[cell.x][cell.y] != CellState::Empty) throw std::runtime_error("Overlapping puzzle stones");
                puzzle.initial[cell.x][cell.y] = color;
            }
        }
        for (int x = 0; x < 9; ++x)
            for (int y = 0; y < 9; ++y)
                if (puzzle.initial[x][y] != CellState::Empty && puzzle.initial.inspectGroup(x,y).liberties.empty())
                    throw std::runtime_error("Initial puzzle has a captured group");
        for (const auto& value : entry.at("targets")) {
            Cell cell = point(value, CellState::Empty);
            cell.state = puzzle.initial[cell.x][cell.y];
            if (cell.state == CellState::Empty) throw std::runtime_error("Empty puzzle target");
            puzzle.targets.push_back(cell);
        }
        if (puzzle.targets.empty()) throw std::runtime_error("Puzzle needs a target");
        for (const auto& line : entry.at("solutions")) {
            Board board = puzzle.initial;
            std::vector<Move> moves;
            CellState player = CellState::Black;
            for (const auto& value : line) {
                Cell c = point(value, player);
                Move move(c.x, c.y, player, false);
                std::string error;
                if (!apply(board, move, error)) throw std::runtime_error("Illegal authored solution");
                moves.push_back(move);
                player = player == CellState::Black ? CellState::White : CellState::Black;
            }
            if (moves.empty() || moves.back().player != CellState::Black || !goalReached(puzzle, board))
                throw std::runtime_error("Authored solution does not meet its objective");
            puzzle.solutions.push_back(std::move(moves));
        }
        if (puzzle.solutions.empty()) throw std::runtime_error("Puzzle needs a solution");
        result.push_back(std::move(puzzle));
    }
    return result;
}

void PuzzleSession::start(const PuzzleDefinition& puzzle) {
    definition = &puzzle;
    current = puzzle.initial;
    played.clear(); last_move.reset(); reveal_step = 0;
    state = PuzzleStatus::Playing;
    feedback = "Black to play.\nBlue rings mark the target.";
}

void PuzzleSession::play(int x, int y) {
    if (!acceptsInput()) return;
    Move move(x,y,CellState::Black,false);
    Board candidate = current;
    if (!apply(candidate, move, feedback)) return;
    current = std::move(candidate);
    last_move = move;
    played.push_back(move);
    auto matches = matchingLines(*definition, played);
    if (matches.empty()) {
        state = PuzzleStatus::Incorrect;
        feedback = "Not an accepted solution.\nRetry or reveal the answer.";
        return;
    }
    const auto& line = *matches.front();
    if (line.size() == played.size()) {
        state = goalReached(*definition, current) ? PuzzleStatus::Solved : PuzzleStatus::Incorrect;
        feedback = state == PuzzleStatus::Solved ? "Solved!\n" + definition->explanation : "Objective not reached.\nPlease retry.";
        return;
    }
    // Opponent replies follow the authored line, without an engine or background work.
    const Move reply = line[played.size()];
    std::string error;
    if (!apply(current, reply, error)) { state = PuzzleStatus::Incorrect; feedback = "Solution data error.\nPlease choose another puzzle."; return; }
    played.push_back(reply); last_move = reply;
    feedback = "White has replied.\nBlack to play again.";
}

void PuzzleSession::revealNext() {
    if (!definition) return;
    if (state != PuzzleStatus::Revealing && state != PuzzleStatus::Revealed) {
        current = definition->initial;
        played.clear(); last_move.reset(); reveal_step = 0;
        state = PuzzleStatus::Revealing;
    }
    if (state == PuzzleStatus::Revealed) return;
    const auto& line = definition->solutions.front();
    const Move move = line[reveal_step++];
    std::string error;
    if (!apply(current, move, error)) { state = PuzzleStatus::Incorrect; feedback = "Solution data error."; return; }
    last_move = move;
    state = reveal_step == line.size() ? PuzzleStatus::Revealed : PuzzleStatus::Revealing;
    feedback = state == PuzzleStatus::Revealed ? "Solution shown.\n" + definition->explanation
        : "Solution step " + std::to_string(reveal_step) + "/" + std::to_string(line.size()) + ".\nChoose Next step to continue.";
}

