#include <UI/PuzzleScreen.h>
#include <algorithm>
#include <exception>

namespace {
const sf::Color ink(30, 56, 47);
const sf::Color muted(80, 98, 86);

void fitText(TextBox& box, sf::Vector2f size, sf::Vector2f position, float preferred_size) {
    box.updateBoxSize(size);
    box.updateBoxPos(position);
    box.updateTextSize(std::min(size.y, preferred_size));
    box.updateTextSizeFitWithScale(0.92f);
}

void panel(sf::RectangleShape& box, sf::Vector2f size, sf::Vector2f position) {
    box.setSize(size);
    box.setOrigin(size / 2.f);
    box.setPosition(position);
    box.setFillColor(sf::Color(247, 241, 224));
    box.setOutlineColor(sf::Color(189, 173, 140));
    box.setOutlineThickness(1.f);
}
}

PuzzleScreen::PuzzleScreen(const AssetManager& assets, UICfg& config)
    : assets(assets), config(config), board(assets),
      heading(assets.getFont("StackSansNotch-Bold")), subtitle(assets.getFont("StackSansNotch-Regular")),
      objective(assets.getFont("StackSansNotch-Bold")), description(assets.getFont("StackSansNotch-Regular")),
      preview_note(assets.getFont("StackSansNotch-Regular")), footer(assets.getFont("StackSansNotch-Regular")),
      back("Back to menu", assets.getFont("StackSansNotch-Regular"), config),
      previous("Previous", assets.getFont("StackSansNotch-Regular"), config),
      next("Next puzzle", assets.getFont("StackSansNotch-Regular"), config),
      retry("Retry", assets.getFont("StackSansNotch-Regular"), config),
      reveal("Reveal Solution", assets.getFont("StackSansNotch-Regular"), config) {
    for (auto* text : { &heading, &subtitle, &objective, &description, &preview_note, &footer }) {
        text->updateBoxColor(sf::Color::Transparent);
        text->updateTextColor(ink);
    }
    subtitle.updateTextColor(muted);
    footer.updateTextColor(muted);
    try { lessons = loadBeginnerPuzzles(); }
    catch (const std::exception&) { collection_error = "Puzzle data could not be loaded. Check assets/puzzles/beginner.json."; }
    progress.resize(lessons.size());
    cards.reserve(lessons.size());
    for (int i = 0; i < static_cast<int>(lessons.size()); ++i) {
        cards.emplace_back(assets.getFont("StackSansNotch-Regular"), config);
        auto& card = cards.back();
        card.title.updateStr(std::to_string(i + 1) + ". " + lessons[i].title);
        card.topic.updateStr(lessons[i].topic);
        for (auto* text : { &card.title, &card.topic }) {
            text->updateBoxColor(sf::Color::Transparent);
            text->updateTextColor(ink);
        }
        card.topic.updateTextColor(muted);
        card.open.updateRespondStr("Puzzle:" + std::to_string(i));
        styleButton(card.open, true);
    }
    back.updateRespondStr("PuzzleBack");
    previous.updateRespondStr("PuzzlePrevious");
    next.updateRespondStr("PuzzleNext");
    styleButton(back, true);
    retry.updateRespondStr("PuzzleRetry");
    reveal.updateRespondStr("PuzzleReveal");
    styleButton(retry, true);
    styleButton(reveal, true);

}

void PuzzleScreen::styleButton(TextureEffectButton& button, bool enabled) {
    button.updateColor(enabled ? sf::Color::White : sf::Color(190, 190, 190));
    button.updateTextEffectColor(enabled ? ink : sf::Color(105, 105, 105));
    button.updateIdleTex(assets.getTexture("button_rectangle_flat"));
    button.updateHoverTex(assets.getTexture(enabled ? "button_rectangle_depth_gradient" : "button_rectangle_flat"));
    button.updateHoldTex(assets.getTexture(enabled ? "button_rectangle_depth_gloss" : "button_rectangle_flat"));
}

void PuzzleScreen::enter() {
    detail = false;
    selected = 0;
    progress = loadPuzzleProgress(lessons, progress_reset);
    progress_save_failed = false;
    board.updateCellNumber(9);
    board.updateBoardUI(config.board_design, assets);
    board.updateStoneUI(config.stone_design, assets);
    resize();
}

void PuzzleScreen::select(int index) {
    if (lessons.empty()) return;
    selected = std::clamp(index, 0, static_cast<int>(lessons.size()) - 1);
    session.start(lessons[selected]);
    detail = true;
    resize();
}

void PuzzleScreen::persistProgress() {
    progress_save_failed = !savePuzzleProgress(lessons, progress);
    if (!progress_save_failed) progress_reset = false;
}

void PuzzleScreen::eventHandle(const sf::Event& event, std::string& respond) {
    if (event.is<sf::Event::Resized>()) resize();
    if (!config.window.hasFocus()) return;
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
            if (detail) { detail = false; resize(); }
            else respond = "ToMenu";
            return;
        }
    }
    std::string action;
    back.eventHandle(event, config, action);
    if (action == "PuzzleBack") {
        if (detail) { detail = false; resize(); }
        else respond = "ToMenu";
        return;
    }
    if (!detail) {
        for (auto& card : cards) card.open.eventHandle(event, config, action);
        for (int i = 0; i < static_cast<int>(lessons.size()); ++i)
            if (action == "Puzzle:" + std::to_string(i)) { select(i); return; }
        return;
    }
    if (selected > 0) previous.eventHandle(event, config, action);
    if (selected + 1 < static_cast<int>(lessons.size())) next.eventHandle(event, config, action);
    retry.eventHandle(event, config, action);
    if (session.status() != PuzzleStatus::Revealed) reveal.eventHandle(event, config, action);
    if (action == "PuzzlePrevious") { select(selected - 1); return; }
    if (action == "PuzzleNext") { select(selected + 1); return; }
    if (action == "PuzzleRetry") {
        session.start(lessons[selected]);
        if (progress_save_failed) persistProgress();
        resize();
        return;
    }
    if (action == "PuzzleReveal") {
        session.revealNext();
        progress[selected].revealed = true;
        persistProgress();
        resize();
        return;
    }
    if (const auto* click = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (click->button != sf::Mouse::Button::Left || !session.acceptsInput()) return;
        const auto point = board.pointAt(click->position);
        if (!point) return;
        session.play(point->x, point->y);
        if (session.status() == PuzzleStatus::Solved) {
            progress[selected].solved = true;
            persistProgress();
        }
        resize();
    }
}

void PuzzleScreen::resize() {
    const float w = static_cast<float>(config.window_size.x);
    const float h = static_cast<float>(config.window_size.y);
    const float gap = std::min(w, h) * 0.025f;
    // Typography grows with the window; the existing fitting helpers handle narrow boxes.
    const float text_scale = h / 720.f;
    const float control_text_size = 26.f * text_scale;
    const int lesson_count = static_cast<int>(lessons.size());
    const auto solved = std::count_if(progress.begin(), progress.end(), [](const PuzzleProgress& p) { return p.solved; });
    heading.updateStr(detail ? std::to_string(selected + 1) + ". " + lessons[selected].title : "Puzzle collection");
    subtitle.updateStr(detail ? "Lesson " + std::to_string(selected + 1) + " / " + std::to_string(lesson_count) + "  |  " + lessons[selected].topic
        : std::to_string(solved) + " / " + std::to_string(lesson_count) + " solved  |  Beginner puzzles");
    back.updateStr(detail ? "All puzzles" : "Back to menu");
    fitText(heading, { w * 0.64f, h * 0.075f }, { w * 0.35f, h * 0.065f }, 36.f * text_scale);
    fitText(subtitle, { w - 2.f * gap, h * 0.045f }, { w / 2.f, h * 0.14f }, 19.f * text_scale);
    back.updateSize({ w * 0.25f, h * 0.065f });
    back.updatePos({ w * 0.85f, h * 0.065f });
    back.updateTextSize(std::min(control_text_size, back.getTextSizeFit(0.85f)));
    footer.updateStr(!collection_error.empty() ? collection_error
        : progress_save_failed ? "Progress could not be saved. Retry or reveal to try saving again."
        : progress_reset ? "Unreadable progress file: starting with a fresh local record."
        : detail ? "Study: British Go Association | " + lessons[selected].reference_section
        : "Choose a puzzle. Blue rings mark the target stones; revealed answers do not count as solved.");
    fitText(footer, { w - 2.f * gap, h * 0.045f }, { w / 2.f, h * 0.955f }, 17.f * text_scale);

    if (!detail) {
        const int columns = w >= 1000.f ? 3 : w >= 560.f ? 2 : 1;
        if (lesson_count == 0) return;
        const int rows = (lesson_count + columns - 1) / columns;
        const float card_w = (w - gap * (columns + 1)) / columns;
        const float card_h = (h * 0.70f - gap * (rows - 1)) / rows;
        float common_size = control_text_size;
        for (int i = 0; i < static_cast<int>(lessons.size()); ++i) {
            auto& card = cards[i];
            const auto& record = progress[i];
            card.topic.updateStr(lessons[i].topic + " | " + (record.solved ? "Solved" : record.revealed ? "Solution viewed" : "Not solved"));
            card.topic.updateTextColor(record.solved ? sf::Color(25, 120, 65) : muted);
            const float x = gap + card_w / 2.f + (i % columns) * (card_w + gap);
            const float top = h * 0.20f + (i / columns) * (card_h + gap);
            panel(card.background, { card_w, card_h }, { x, top + card_h / 2.f });
            if (columns == 1) {
                const float text_x = x - card_w * 0.16f;
                fitText(card.title, { card_w * 0.60f, card_h * 0.38f }, { text_x, top + card_h * 0.32f }, 21.f * text_scale);
                fitText(card.topic, { card_w * 0.60f, card_h * 0.26f }, { text_x, top + card_h * 0.70f }, 15.f * text_scale);
                card.open.updateSize({ card_w * 0.28f, card_h * 0.58f });
                card.open.updatePos({ x + card_w * 0.32f, top + card_h / 2.f });
            }
            else {
                fitText(card.title, { card_w * 0.90f, card_h * 0.25f }, { x, top + card_h * 0.22f }, 25.f * text_scale);
                fitText(card.topic, { card_w * 0.90f, card_h * 0.18f }, { x, top + card_h * 0.47f }, 18.f * text_scale);
                card.open.updateSize({ card_w * 0.76f, card_h * 0.25f });
                card.open.updatePos({ x, top + card_h * 0.77f });
            }
            common_size = std::min(common_size, card.open.getTextSizeFit(0.85f));
        }
        for (auto& card : cards) card.open.updateTextSize(common_size);
        return;
    }

    const bool wide = w >= 900.f;
    const float board_size = wide ? std::min(w * 0.57f, h * 0.69f) : std::min(w - 2.f * gap, h * 0.41f);
    board.updateSize(board_size);
    board.updatePos({ wide ? w * 0.31f : w / 2.f, h * 0.21f + board_size / 2.f });
    board.update();
    const float panel_w = wide ? w * 0.33f : w - 2.f * gap;
    const float panel_top = wide ? h * 0.21f : h * 0.21f + board_size + gap;
    const float panel_h = h * 0.91f - panel_top;
    const float x = wide ? w * 0.81f : w / 2.f;
    panel(detail_panel, { panel_w, panel_h }, { x, panel_top + panel_h / 2.f });
    objective.updateStr("Objective");
    description.updateStr(lessons[selected].objective);
    fitText(objective, { panel_w * 0.9f, panel_h * 0.12f }, { x, panel_top + panel_h * 0.10f }, 25.f * text_scale);
    fitText(description, { panel_w * 0.88f, panel_h * 0.22f }, { x, panel_top + panel_h * 0.30f }, 20.f * text_scale);
    preview_note.updateStr(session.message());
    preview_note.updateTextColor(session.status() == PuzzleStatus::Solved ? sf::Color(25, 120, 65)
        : session.status() == PuzzleStatus::Incorrect ? sf::Color(160, 40, 40) : ink);
    reveal.updateStr(session.status() == PuzzleStatus::Revealing ? "Next step"
        : session.status() == PuzzleStatus::Revealed ? "Solution shown" : "Reveal Solution");
    styleButton(retry, true);
    styleButton(reveal, session.status() != PuzzleStatus::Revealed);
    fitText(preview_note, { panel_w * 0.9f, panel_h * 0.17f }, { x, panel_top + panel_h * 0.48f }, 16.f * text_scale);
    styleButton(previous, selected > 0);
    styleButton(next, selected + 1 < lesson_count);
    TextureEffectButton* buttons[] = { &retry, &reveal, &previous, &next };
    float common_size = control_text_size;
    for (int i = 0; i < 4; ++i) {
        buttons[i]->updateSize({ panel_w * 0.43f, panel_h * 0.14f });
        buttons[i]->updatePos({ x + (i % 2 == 0 ? -1.f : 1.f) * panel_w * 0.235f,
            panel_top + panel_h * (i < 2 ? 0.68f : 0.86f) });
        common_size = std::min(common_size, buttons[i]->getTextSizeFit(0.85f));
    }
    for (auto* button : buttons) button->updateTextSize(common_size);
}

void PuzzleScreen::draw() {
    config.window.clear(sf::Color(240, 217, 181));
    heading.draw(config.window);
    subtitle.draw(config.window);
    back.draw(config.window);
    footer.draw(config.window);
    if (!detail) {
        for (auto& card : cards) {
            config.window.draw(card.background);
            card.title.draw(config.window);
            card.topic.draw(config.window);
            card.open.draw(config.window);
        }
    }
    else {
        const bool show_hover = config.window.hasFocus() && session.acceptsInput();
        if (show_hover)
            board.hoverStone(sf::Mouse::getPosition(config.window), session.board(), CellState::Black);
        board.draw(config.window, session.board(), session.lastMove(), show_hover);
        board.drawPuzzleTargets(config.window, lessons[selected].targets,
            session.status() == PuzzleStatus::Solved ? sf::Color(30, 175, 85) : sf::Color(20, 135, 230));
        config.window.draw(detail_panel);
        objective.draw(config.window);
        description.draw(config.window);
        preview_note.draw(config.window);
        for (auto* button : { &retry, &reveal, &previous, &next }) button->draw(config.window);
    }
}
