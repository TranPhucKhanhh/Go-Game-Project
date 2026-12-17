#pragma once
#include<SFML/Graphics.hpp>
#include<core/AssetManager.h>
#include<game/Board.h>
#include<game/Game.h>
#include<model/UICfg.h>
#include<model/Move.h>
#include<functional>
#include<optional>

class BaseButton {
public:

	BaseButton(UICfg& _ui_cfg) :  ui_cfg(_ui_cfg) {
	}

	// Return value
	const sf::Vector2f getPos() const { return position; };
	const sf::Vector2f getSize() const { return size; };
	bool isHovered() const { return hovered; };
	bool isMousePress() const { return mouse_hold && hovered; };

	// Update value
	void updateOutlineThickness(const float& thickness) { button.setOutlineThickness(thickness); };
	void updateOutlineColor(const sf::Color& color) { button.setOutlineColor(color); };
	void updatePos(const sf::Vector2f& _position) { position = _position; updateState(); };
	void updateSize(const sf::Vector2f& _size) { size = _size; updateState(); };
	void updateBorder(const float& thickness, const sf::Color& color) { button.setOutlineColor(color), button.setOutlineThickness(thickness); };
	void updateRespondStr(const std::string& respond_str) { on_click_respond = respond_str; }
	
	void updateOpacity(const float& c) { button_color.a = c;  button.setFillColor(button_color); };
	void updateColor(const sf::Color& _c) { button_color = _c; button.setFillColor(button_color); }
	void updateTexture(const sf::Texture& _t) { button.setTexture(&_t); }

	// Event check and update
	void checkHover(const sf::Vector2i& mouse_pos);

	virtual void eventHandle(const sf::Event& event, const UICfg& ui_cfg, std::string& respond);
	virtual void updateState();
	virtual void updateEffect();

	virtual void draw(sf::RenderWindow& window);

	// Animation or effect function
	virtual void onIdle();

	virtual void onHover();

	virtual void onMouseHold();

protected:
	sf::RectangleShape button;

	sf::Vector2f position = { 0.f,0.f };
	sf::Vector2f size = { 0.f,0.f };

	std::string on_click_respond;

	bool hovered = false;
	bool mouse_hold = false;

	sf::Color button_color = { 100, 100, 200 };

	UICfg &ui_cfg;
};

class ThumbButton : public BaseButton {
public:
	using BaseButton::BaseButton;
	void eventHandle(const sf::Event& event, const UICfg& ui_cfg, std::string& respond) override;
	void updateEffect() override;
protected:
	bool on_hold = false;
};


class TextButton : public BaseButton {
public:
	// Color for text
	sf::Color normal_text_color{ 255, 255, 255 };
	sf::Color hover_text_color{ 255, 255, 255 };

	TextButton(const std::string& str, const sf::Font& font, UICfg& _ui_cfg);

	// Return value
	float getTextSizeFit(const float _ratio);
	std::string getString() const { return text.getString(); };

	// update value
	void updateTextSize(unsigned int _text_size) { text_size = _text_size; updateState(); };
	void updateStr(const std::string& _text) { text.setString(_text); updateState(); }
	void updateTextSizeFit(const float _ratio);
	void updateState() override;

	// draw
	void draw(sf::RenderWindow& window) override;

protected:
	sf::Text text;
	unsigned int text_size = 0;
};

class TextureEffectButton : public TextButton {
public:
	using TextButton::TextButton;

	void updateTextEffectColor(const sf::Color& _c) { text_idle_color = text_hover_color = text_hold_color = _c;  }
	void updateTextEffectColor(const sf::Color& _c, const sf::Color& _c2, const sf::Color& _c3) { text_idle_color = _c; text_hover_color = _c2; text_hold_color = _c3; };

	void onIdle() override;
	void onHover() override;
	void onMouseHold() override;
	void updateEffect() override;

	void updateIdleTex(const sf::Texture& _t) {idle_tex = _t;}
	void updateHoverTex(const sf::Texture& _t) { hover_tex = _t; }
	void updateHoldTex(const sf::Texture& _t) { hold_tex = _t; }
	void updateForceTex(const int &a) { force_tex = a; }

	int getForceTex() const { return force_tex; }
private:
	sf::Texture idle_tex, hover_tex, hold_tex;
	sf::Color text_idle_color, text_hover_color, text_hold_color;

	int force_tex = 0;
};

class BoardUI {
public:
	BoardUI(const AssetManager &_asset_manager);
	void draw(sf::RenderWindow& window, const Board& current_board,
		const std::optional<Move>& last_move = std::nullopt, bool show_hover = false);
	std::string drawAssistance(sf::RenderWindow& window, const Board& current_board,
		const sf::Vector2i& mouse_pos) const;
	void drawScoring(sf::RenderWindow& window, const AreaScore& score,
		const std::vector<std::vector<bool>>& dead_stones) const;
	void scoringClick(const sf::Vector2i& mouse_pos, Game& game) const;
	std::optional<sf::Vector2i> pointAt(const sf::Vector2i& mouse_pos) const { return intersectionAt(mouse_pos); }
	void drawPuzzleTargets(sf::RenderWindow& window, const std::vector<Cell>& targets, sf::Color color) const;
	void drawMoveNumbers(sf::RenderWindow& window, const Board& current_board,
		const std::vector<std::vector<int>>& numbers, int selected_move) const;

	// Return value
	sf::Vector2f getPos() const { return position; }
	sf::Vector2f getSize() const { return { canvas_size,canvas_size }; }
	bool isHoverValid() const { return hoverOnStone; }
	
	// Update the board UI 
	void updateCellNumber(const int& size) { board_cell_number = size; }
	void updatePos(const sf::Vector2f& _position) { position = _position; }
	void updateSize(const float& _size);
	void updateTexture(const sf::Texture& texure) { board_background = texure; }
	void updateBoardUI(const std::string& _design, const AssetManager& asset_manager);
	void updateStoneUI(const std::string& _design, const AssetManager& asset_manager);

	// update stone
	void updateRadiusSprite(sf::Sprite &_sprite, const float& _size);
	//void updateStoneTexture(const sf::Texture& w_texture, const sf::Texture& b_texture) { white_texture = w_texture, black_texture = b_texture; };

	// React to mouse event
	void hoverStone(const sf::Vector2i& mouse_pos, const Game& game);
	void hoverStone(const sf::Vector2i& mouse_pos, const Board& current_board, CellState player);

	void placeStone(const sf::Vector2i& mouse_pos, Game& game) const;

	// Apply all changes to the board before draw
	void update();
	void updateStone();

private:
	void drawStarPoints(sf::RenderWindow& window) const;
	std::optional<sf::Vector2i> intersectionAt(const sf::Vector2i& mouse_pos) const;

	sf::RectangleShape canvas;
	sf::RectangleShape board;
	sf::Texture board_background;

	sf::Vector2f position;
	sf::Vector2f start_position;
	float canvas_size;
	float board_size;
	float canvas_padding;
	float board_padding;
	float grid_size;
	float inner_percent = 0.45;

	int board_cell_number = 0;

	sf::Sprite stone, predict_stone;
	sf::Vector2i pos = { -1,-1 };

	float stone_size;
	bool hoverOnStone = 0;

	sf::Texture white_texture, black_texture;
	sf::Font font;
	sf::Color line_color, text_color;

	
};

class TextBox {
public:

	TextBox(const sf::Font& font) : text(font) {};

	// Return value
	float getTextSizeFit(const float _ratio);
	sf::Vector2f getPos() const { return position; };
	sf::Vector2f getSize() const { return box.getSize(); };
	bool containPoint(const sf::Vector2f& point) const {
		sf::FloatRect rect = box.getGlobalBounds();
		return rect.contains(point);
	}

	// Update value
	void updateBoxPos(const sf::Vector2f& _position) { position = _position; update(); };
	void updateBoxSize(const sf::Vector2f& _size) { box.setSize(_size); update(); };
	void updateBoxColor(const sf::Color& color) { box.setFillColor(color); }
	void updateBoxTexture(const sf::Texture& _t) { box.setTexture(&_t); }
	void updateBoxOpacity(const uint8_t& c) { sf::Color _color = { 255,255,255,c };  box.setFillColor(_color); };

	void updateOutlineThickness(const float& thickness) { box.setOutlineThickness(thickness); };
	void updateOutlineColor(const sf::Color& color) { box.setOutlineColor(color); };

	void updateTextColor(const sf::Color& color) { text.setFillColor(color); }
	void updateTextSize(const float& size) { text.setCharacterSize(size); update(); }
	void updateTextSizeFit(const float _ratio);
	void updateStr(const std::string& _text) { text.setString(_text); update(); }
	void update();

	void draw(sf::RenderWindow& window) const;

	void updateTextSizeFitWithScale(const float _ratio);

private:
	sf::RectangleShape box;
	sf::Text text;

	sf::Vector2f position;
};

class Slider {
public:
	float value = 0;
	bool show = false;
	std::string direction = "Right";

	sf::Color handle_color = sf::Color({ 0, 0, 0 });
	sf::Color slide_color = sf::Color({ 255, 255, 255 });
	sf::Color fill_color = sf::Color({ 173, 240, 199 });

	Slider(const AssetManager &asset_manger, UICfg& _ui_cfg);

	// Return value
	sf::Vector2f getSize() const { return size; };
	sf::Vector2f getPos() const { return position; };

	// update value
	void updateSize(const sf::Vector2f& _size) { size = _size; updateState(); };
	void updatePos(const sf::Vector2f& _pos) { position = _pos; updateState(); };

	void updateState();

	void eventHandle(const sf::Event& event, const UICfg& ui_cfg);

	void draw(sf::RenderWindow& window);
private:
	sf::RectangleShape slide, fill;
	ThumbButton handle;

	sf::Vector2i mouse_last_pos = { -1,-1 };
	sf::Vector2f position = { 0,0 }, size = { 0,0 };
	sf::Vector2u tex_size = { 0,0 };

	float pre_value = 0;

	bool hold = false;
};

class Scroll {
public:
	Scroll(UICfg& _ui_cfg) : thumb(_ui_cfg) { thumb.updateColor({ 101,115,126 }); };

	// Return value
	const sf::Vector2f getPos() const { return position; };
	const sf::Vector2f getSize() const { return size; };
	int getPreviewSize() const { return preview_size; };
	int getContentSize() const { return (int) content.size(); };
	int getIndex() const { return index; };
	std::string getContentStr(const int& _index) const { return (_index < content.size()) ? content[_index].getString() : ""; };

	// Update value and index	
	void updateSize(const sf::Vector2f& _size) { size = _size; updateState(); };
	void updatePos(const sf::Vector2f& _pos) { position = _pos; updateState(); };
	void updateContent(const TextButton _content) { content.push_back(_content); updateState(); };
	void clearContent() { content.clear(); index = 0; updateState(); };
	void updatePreviewSize(const int& _preview_size) { preview_size = _preview_size; updateState(); };
	void updateIndex(const int& _index) { index = _index; updateState(); };
	void updateThumbTexture(const sf::Texture& _t) { thumb.updateTexture(_t); }
	void updateThumbColor(const sf::Color& _c) { thumb.updateColor(_c); };
	void updateContentColor(int item, const sf::Color& color) {
		if (item >= 0 && item < static_cast<int>(content.size())) content[item].updateColor(color);
	}
	void deleteLastContent();
	void updateState();

	// event handle & draw
	void eventHandle(const sf::Event& event, const UICfg& ui_cfg, std::string& respond);
	void draw(sf::RenderWindow& window);

private:
	sf::Vector2f position, size;
	int preview_size = 0;
	int index = 0;
	float _thumb_pos;
	float last_mouse_pos_y = -1;

	int pre_index = 0;

	sf::RectangleShape container, placeholder;
	ThumbButton thumb;
	std::vector<TextButton> content;
};

class BaseNotification {
public:
	// Accesible values
	sf::Color title_color = sf::Color({ 0, 0, 0 });
	sf::Color notification_color = sf::Color({ 0, 0, 0 });
	sf::Color container_color = sf::Color({ 255,204,0 });
	sf::Color background_color = sf::Color({ 0, 0, 0, 150 });

	BaseNotification(const sf::Font &_font);

	// Return value
	sf::Vector2f getPos() const { return position; };
	sf::Vector2f getSize() const { return size; };
	bool onScreen() const { return on_screen; };

	// Update value
	void updateSize(const sf::Vector2f& _size) { size = _size; updateState(); };
	void updatePos(const sf::Vector2f& _pos) { position = _pos; updateState(); };
	void updateTitleStr(const std::string& _str) { title.updateStr(_str); updateState();};
	void updateNotificationStr(const std::string& _str) { notification.updateStr(_str); updateState();};
	void updateOutlineThickness(const float& thickness) { container.setOutlineThickness(thickness); };
	void updateOutlineColor(const sf::Color& color) { container.setOutlineColor(color); };
	virtual void updateOnScreen(const bool &_on) { on_screen = _on; };


	void clearSelection() { selection.clear(); };
	void addSelection(const TextureEffectButton& button) { selection.push_back(button); updateState();  };
	
	// Update state, draw and event handle
	virtual void updateState();
	virtual void draw(sf::RenderWindow& window);
	virtual void eventHandle(const sf::Event& event, const UICfg& ui_cfg, std::string& respond);
protected:
	sf::RectangleShape container, background;
	TextBox title, notification;
	std::vector<TextureEffectButton> selection;

	sf::Vector2f size, position, _selection_size;
	bool on_screen = false;
	bool reserve_input_space = false;
};

class TextInputNotification : public BaseNotification {
public:
	sf::Color input_box_color = sf::Color({ 255, 255, 255 });
	sf::Color input_text_color = sf::Color({ 0, 0, 0 });

	TextInputNotification(const sf::Font& _font);

	// Return value
	std::string getInputStr() const { return input_str; };
	
	// Update value
	void updateMaxInputLength(const unsigned int& length) { max_input_length = length; };
	void updateOnScreen(const bool& _on) override { on_screen = _on; };
	void clearStr() { input_str.clear(); input_box.updateStr(input_str); };

	// Event handle & draw
	void updateState() override;
	void draw(sf::RenderWindow& window) override;
	void eventHandle(const sf::Event& event, const UICfg& ui_cfg, std::string& respond) override;
private:
	std::string input_str;
	TextBox input_box;
	unsigned int max_input_length = 20;

	bool input_focus = true;
	bool mouse_release = true;
};
