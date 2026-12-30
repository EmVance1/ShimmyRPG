#pragma once
#include <SFML/Graphics.hpp>
#include "gui/gui.h"
#include "game/event.h"


class Game;
class Entity;
struct Portal;

namespace shmy::sim {


class TurnBased {
private:
    Game* p_game = nullptr;
    std::shared_ptr<gui::Panel> root;
    gui::Text* tooltip;
    gui::VerticalList* ctx_menu;
    sf::Vector2f m_oldmap;

    Entity& entity(uint32_t handle);

public:
    void init(Game* _game);
    void show();
    void hide();

    void signal_action(const Event& event);
    void handle_input(const sf::Event& event);
    void handle_event(const shmy::Event& event);
    void update();
};

}
