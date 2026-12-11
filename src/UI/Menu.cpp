#include<SFML/Graphics.hpp>
#include<UI/Menu.h>
#include<UI/Component.h>
#include<model/UICfg.h>
#include<core/AssetManager.h>
#include<algorithm>
#include<iostream>


Menu::Menu(const AssetManager& _asset_manager, UICfg& ui_cfg)
    : asset_manager(_asset_manager), ui_cfg(ui_cfg),
    start_button("START", _asset_manager.getFont("Metal-Glass"), ui_cfg), 
    puzzle_button("PUZZLES", _asset_manager.getFont("Metal-Glass"), ui_cfg),
    setting_button("SETTING", _asset_manager.getFont("Metal-Glass"), ui_cfg),
    exit_game_button("Exit Game", _asset_manager.getFont("Spicy-Sale"), ui_cfg),
    title(_asset_manager.getFont("Spicy-Sale"), "Go Game"),
    credit(_asset_manager.getFont("RobotoSlab-Bold"))
{

    title.setFillColor(sf::Color(0, 0, 0));
    credit.updateBoxColor(sf::Color::Transparent);
    credit.updateTextColor(sf::Color::Black);
    credit.updateStr("Created by Tran Phuc Khanh and Ly Tuan Kiet");

    start_button.updateRespondStr("Start");
    start_button.updateTextEffectColor(sf::Color::Black, sf::Color::White, sf::Color::White);
    start_button.updateIdleTex(asset_manager.getTexture("button_rectangle_depth_border"));
    start_button.updateHoverTex(asset_manager.getTexture("button_rectangle_depth_gradient"));
    start_button.updateHoldTex(asset_manager.getTexture("button_rectangle_depth_gloss"));

    puzzle_button.updateRespondStr("OpenPuzzles");
    puzzle_button.updateTextEffectColor(sf::Color::Black, sf::Color::White, sf::Color::White);
    puzzle_button.updateIdleTex(asset_manager.getTexture("button_rectangle_depth_border"));
    puzzle_button.updateHoverTex(asset_manager.getTexture("button_rectangle_depth_gradient"));
    puzzle_button.updateHoldTex(asset_manager.getTexture("button_rectangle_depth_gloss"));
    
    setting_button.updateRespondStr("Setting");
    setting_button.updateTextEffectColor(sf::Color::Black, sf::Color::White, sf::Color::White);
    setting_button.updateIdleTex(asset_manager.getTexture("button_rectangle_depth_border"));
    setting_button.updateHoverTex(asset_manager.getTexture("button_rectangle_depth_gradient"));
    setting_button.updateHoldTex(asset_manager.getTexture("button_rectangle_depth_gloss"));

    exit_game_button.updateRespondStr("Exit");
    exit_game_button.updateTextEffectColor(sf::Color::White);
    exit_game_button.updateIdleTex(asset_manager.getTexture("button_rectangle_depth_gradient-red"));
    exit_game_button.updateHoverTex(asset_manager.getTexture("button_rectangle_depth_gloss-red"));
    exit_game_button.updateHoldTex(asset_manager.getTexture("button_rectangle_depth_flat-red"));
    
    resize();
	
    std::cerr << "Load Menu UI successfully." << std::endl;
}

void Menu::enter() {
    updateEventHandle();
    resize();
}

void Menu::eventHandle(const sf::Event &event, std::string& event_respond) {
    if (event.is<sf::Event::Resized>()) {
        resize();
    }

    std::string respond = "";
    start_button.eventHandle(event, ui_cfg, respond);
    puzzle_button.eventHandle(event, ui_cfg, respond);
    setting_button.eventHandle(event, ui_cfg, respond);
    exit_game_button.eventHandle(event, ui_cfg, respond);

    if (respond == "Start") {
        event_respond = "GameNewOption";
    }
    else if (respond == "OpenPuzzles") {
        event_respond = "OpenPuzzles";
    }
    else if (respond == "Setting") {
        event_respond = "OpenSetting";
    }
    else if (respond == "Exit") {
        event_respond = "GameExit";
    }
}

void Menu::draw() {
    ui_cfg.window.clear(sf::Color(240, 217, 181));
    
    start_button.draw(ui_cfg.window);
    puzzle_button.draw(ui_cfg.window);
    
    setting_button.draw(ui_cfg.window);

    exit_game_button.draw(ui_cfg.window);
    
    ui_cfg.window.draw(title);

    credit.draw(ui_cfg.window);

}

void Menu::resize() {
    float scale = std::min(ui_cfg.window_size.x / 5.f, ui_cfg.window_size.y / 7.f * 3);
    sf::Vector2f button_size;
    button_size.x = std::min(500.f, std::max(scale, 300.f));
    button_size.y = std::min(100.f, ui_cfg.window_size.y * 0.105f);

    margin = ui_cfg.window_size.y * 0.025f;

    start_button.updateSize(button_size);
    start_button.updatePos({ ui_cfg.window_size.x / 2.f, ui_cfg.window_size.y * 0.38f });

    puzzle_button.updateSize(button_size);
    puzzle_button.updatePos({ ui_cfg.window_size.x / 2.f, start_button.getPos().y + margin + button_size.y });

    setting_button.updateSize(button_size);
    setting_button.updatePos({ ui_cfg.window_size.x / 2.f, puzzle_button.getPos().y + margin + button_size.y });

    exit_game_button.updateSize(button_size);
    exit_game_button.updatePos({ ui_cfg.window_size.x / 2.f, setting_button.getPos().y + margin + button_size.y});
    const float common_size = std::min({ start_button.getTextSizeFit(0.9f), puzzle_button.getTextSizeFit(0.9f),
        setting_button.getTextSizeFit(0.9f), exit_game_button.getTextSizeFit(0.9f) });
    for (auto* button : { &start_button, &puzzle_button, &setting_button, &exit_game_button })
        button->updateTextSize(common_size);

    title.setCharacterSize(std::min(ui_cfg.window_size.x, ui_cfg.window_size.y) / 7);

    sf::FloatRect title_bound = title.getLocalBounds();
    title.setOrigin({ title_bound.position.x + title_bound.size.x / 2.f, title_bound.position.y + title_bound.size.y / 2.f });
    const float title_scale = title_bound.size.x > 0.f ? std::min(1.f, ui_cfg.window_size.x * 0.85f / title_bound.size.x) : 1.f;
    title.setScale({ title_scale, title_scale });
    title.setPosition({ ui_cfg.window_size.x / 2.f, ui_cfg.window_size.y * 0.18f });


    credit.updateBoxSize({ ui_cfg.window_size.x * 0.8f, ui_cfg.window_size.y / 20.f});
    credit.updateBoxPos({ ui_cfg.window_size.x / 2.f, ui_cfg.window_size.y - credit.getSize().y });
    credit.updateTextSizeFit(0.9f);
}
