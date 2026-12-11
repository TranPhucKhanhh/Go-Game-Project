#pragma once
#include <UI/Component.h>
#include <core/AssetManager.h>
#include <model/UICfg.h>
#include <vector>

// Presentation and navigation only. No live Game, puzzle evaluation or progress storage.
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
        Card(const sf::Font& font, UICfg& config) : title(font), topic(font), open("View puzzle", font, config) {}
    };

    const AssetManager& assets;
    UICfg& config;
    BoardUI board;
    Board preview{9};
    std::vector<Card> cards;
    TextBox heading, subtitle, objective, description, preview_note, footer;
    sf::RectangleShape detail_panel;
    TextureEffectButton back, previous, next, retry, reveal;
    bool detail = false;
    int selected = 0;

    void select(int index);
    void styleButton(TextureEffectButton& button, bool enabled);
};
