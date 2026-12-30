#pragma once
#include <SFML/Graphics.hpp>
#include <sfutil/lineshape.h>
#include <vector>


class Game;
struct Scene;

class Debugger {
private:
    inline static constexpr bool DEBUG_ENABLED = SHMY_DEBUG;

    std::unordered_map<std::string, sf::CircleShape> m_colliders;
    std::unordered_map<std::string, sf::VertexArray> m_boundaries;
    std::unordered_map<std::string, sf::RectangleShape> m_outlines;
    std::vector<sf::RectangleShape> m_triggers;
    std::vector<sf::Vertex> m_pathfinder;
    sfu::LineShape m_motionguide_line;
    sf::ConvexShape m_origin_marker;
    sf::RectangleShape m_xaxis;
    sf::RectangleShape m_yaxis;
    bool console_open = false;
    char console[128] = { 0 };
    std::string console_out;

    sf::Vector2i cursor_screen;
    sf::Vector2f cursor_cart;
    sf::Vector2f cursor_world;

    Game* p_game;
    Scene* p_scene;

private:
    void handle_command();

    void impl_init(Scene* scene);
    void impl_handle_input(const sf::Event& event);
    void impl_update();
    void impl_render_map(sf::RenderTarget& target) const;
    void impl_render(sf::RenderTarget& target) const;

public:
    Debugger() = default;

    void init(Scene* scene) { if constexpr (DEBUG_ENABLED) impl_init(scene); }
    void handle_input(const sf::Event& event) { if constexpr (DEBUG_ENABLED) impl_handle_input(event); }
    void update() { if constexpr (DEBUG_ENABLED) impl_update(); }
    void render_map(sf::RenderTarget& target) const { if constexpr (DEBUG_ENABLED) impl_render_map(target); }
    void render(sf::RenderTarget& target) const { if constexpr (DEBUG_ENABLED) impl_render(target); }
};

