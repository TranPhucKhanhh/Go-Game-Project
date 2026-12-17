#pragma once
#include <UI/Component.h>
#include <core/AssetManager.h>
#include <model/UICfg.h>
#include <game/Puzzle.h>
#include <vector>

// Puzzle sessions remain independent of the live match and its history.
class PuzzleScreen {
public:
    PuzzleScreen(const AssetManager& assets, UICfg& config);
    void enter();
    void eventHandle(const sf::Event& event, std::string& respond);
    void resize();
    void draw();

private:
    struct Card {
        sf::RectangleShape background;
        TextBox title, topic;
        TextureEffectButton open;
        Card(const sf::Font& font, UICfg& config) : title(font), topic(font), open("Play puzzle", font, config) {}
    };

    const AssetManager& assets;
    UICfg& config;
    BoardUI board;
    std::vector<PuzzleDefinition> lessons;
    PuzzleSession session;
    std::vector<PuzzleProgress> progress;
    std::string collection_error;
    bool progress_reset = false, progress_save_failed = false;
    std::vector<Card> cards;
    TextBox heading, subtitle, objective, description, preview_note, footer;
    sf::RectangleShape detail_panel;
    TextureEffectButton back, previous, next, retry, reveal;
    bool detail = false;
    int selected = 0;

    void select(int index);
    void persistProgress();
    void styleButton(TextureEffectButton& button, bool enabled);
};
