#pragma once
#include <game/Board.h>
#include <string>
#include <vector>
#include <optional>

struct PuzzleDefinition {
    std::string id, title, topic, objective, explanation, reference, reference_section;
    Board initial{9};
    std::vector<Cell> targets;
    std::vector<std::vector<Move>> solutions;
    std::string goal;
    int minimum = 1;
};

std::vector<PuzzleDefinition> loadBeginnerPuzzles();

enum class PuzzleStatus { Playing, Incorrect, Solved, Revealing, Revealed };

class PuzzleSession {
public:
    void start(const PuzzleDefinition& puzzle);
    void play(int x, int y);
    void revealNext();
    const Board& board() const { return current; }
    const std::optional<Move>& lastMove() const { return last_move; }
    PuzzleStatus status() const { return state; }
    const std::string& message() const { return feedback; }
    bool acceptsInput() const { return definition && state == PuzzleStatus::Playing; }
private:
    const PuzzleDefinition* definition = nullptr;
    Board current{9};
    std::vector<Move> played;
    std::optional<Move> last_move;
    PuzzleStatus state = PuzzleStatus::Playing;
    std::string feedback;
    std::size_t reveal_step = 0;
};

struct PuzzleProgress {
    bool solved = false;
    bool revealed = false;
};

std::vector<PuzzleProgress> loadPuzzleProgress(const std::vector<PuzzleDefinition>& puzzles, bool& recovered);
bool savePuzzleProgress(const std::vector<PuzzleDefinition>& puzzles, const std::vector<PuzzleProgress>& progress);
