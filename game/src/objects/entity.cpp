#include "pch.h"
#include "entity.h"
#include "util/deltatime.h"


float SortBoundary::get_threshold(const sf::Vector2f& point) const {
    if (std::abs(right.x - left.x) < 0.0001f) {
        return point.y;
    }
    if (point.x < left.x || point.x > right.x) {
        return point.y;
    }
    const auto dx = right.x - left.x;
    const auto dy = right.y - left.y;
    const auto m = dy / dx;
    const auto q = left.y - (m * left.x);
    return m * point.x + q;
}

sf::Vector2f SortBoundary::get_center_of_mass() const {
    if (is_point) {
        return left;
    } else {
        return left + (right - left) * 0.5f;
    }
}


Entity::Entity(
        const std::string& id,
        const std::string& name,
        const sfu::TextureAtlas& texture,
        const sfu::TextureAtlas& outline,
        const sfu::AlphaMap& bitmap,
        const nav::Mesh* pathfinder)
    : m_id(id),
    m_name(name),
    m_bitmap(bitmap),
    m_sprite(texture),
    m_outline_sprite(outline),
    m_tracker(pathfinder)
{
    if (is_character()) {
        m_sprite.setOrigin(sf::Vector2f((float)texture.getCellSize().x * 0.5f, (float)texture.getCellSize().y - 10.f));
        m_outline_sprite.setOrigin(m_sprite.getOrigin());
        m_collider.radius = (float)texture.getCellSize().x / pathfinder->display_scale / 4;
        m_boundary.is_point = true;
    } else {
        m_boundary.is_point = false;
    }
    if (texture.getDimensions().x > 1) {
        m_sprite.setFramerate(4);
        m_sprite.setIsLooped(true);
        m_sprite.setIsPlaying(true);
    }
    m_outline_sprite.setColor(sf::Color::Red);
}


const std::string& Entity::id() const {
    return m_id;
}

const std::string& Entity::name() const {
    return m_name;
}

const sfu::AnimatedSprite& Entity::get_sprite() const {
    return m_sprite;
}

const sfu::AnimatedSprite& Entity::get_outline_sprite() const {
    return m_outline_sprite;
}

sf::FloatRect Entity::get_AABB() const {
    return { m_sprite.getPosition() - m_sprite.getOrigin(), (sf::Vector2f)m_sprite.getAnimation().getCellSize() };
}

sfu::FloatCircle Entity::get_trigger_collider() const {
    return m_collider;
}

void Entity::set_navmesh(const nav::Mesh* pathfinder) {
    m_tracker.set_mesh(pathfinder);
}


void Entity::set_animation(size_t index) {
    m_sprite.setRow((uint32_t)index);
}

void Entity::set_position(const sf::Vector2f& position, const sf::Transform& world_to_screen) {
    m_tracker.set_position({ position.x, position.y });
    m_sprite.setPosition(world_to_screen.transformPoint(position));
    m_outline_sprite.setPosition(m_sprite.getPosition());
    m_collider.position = position;
}

void Entity::set_sprite_position(const sf::Vector2f& position) {
    m_sprite.setPosition(position);
    m_outline_sprite.setPosition(position);
}

nav::Vector2f Entity::get_world_position(const sf::Transform& screen_to_world) const {
    if (is_character()) {
        return m_tracker.get_position();
    } else {
        const auto topl = m_sprite.getPosition() - m_sprite.getOrigin();
        const auto temp = screen_to_world.transformPoint(topl + m_boundary.get_center_of_mass());
        return { temp.x, temp.y };
    }
}

sf::Vector2f Entity::get_tooltip_position() const {
    const auto temp = (m_sprite.getPosition() - m_sprite.getOrigin());
    const auto cell = (sf::Vector2f)m_sprite.getAnimation().getCellSize();
    return temp + sf::Vector2f(cell.x * 0.5f, cell.y * 0.3f);
}

void Entity::set_sorting_boundary(const sf::Vector2f& pos) {
    m_boundary.left = pos;
    m_boundary.is_point = true;
}

void Entity::set_sorting_boundary(const sf::Vector2f& left, const sf::Vector2f& right) {
    m_boundary.left = left;
    m_boundary.right = right;
    m_boundary.is_point = false;
}

SortBoundary Entity::get_sorting_boundary() const {
    return {
        m_boundary.left + m_sprite.getPosition(),
        m_boundary.right + m_sprite.getPosition(),
        m_boundary.is_point
    };
}


bool Entity::contains(const sf::Vector2f& point) const {
    if (!get_AABB().contains(point)) {
        return false;
    }
    const auto inv = m_sprite.getInverseTransform().transformPoint(point);
    if ((int)inv.x < 0 || (int)inv.x >= (int)m_bitmap.getSize().x ||
        (int)inv.y < 0 || (int)inv.y >= (int)m_bitmap.getSize().y) {
        return false;
    }
    return m_bitmap.getPixel(sf::Vector2u(inv));
}

void Entity::set_hovered(bool hovered) {
    m_is_hovered = hovered;
}


void Entity::push_action_to_front(const shmy::sim::Event& action) {
    // std::cout << "push front: " << m_id << "\n";
    m_queue.push_front(action);
}

void Entity::push_action(const shmy::sim::Event& action) {
    // std::cout << "push back: " << m_id << "\n";
    m_queue.push_back(action);
}

std::optional<shmy::sim::Event> Entity::poll_action() {
    if (m_busy_target != BusyTarget::None || m_queue.empty()) return {};
    const auto act = m_queue.front();
    m_queue.pop_front();
    // std::cout << "pop: " << m_id << ", rem: " << m_queue.size() << "\n";
    return act;
}


void Entity::update(const sf::Transform& world_to_screen) {
    if (is_character()) {
        m_tracker.update(shmy::core::Time::deltatime());
        const auto pos = m_tracker.get_position();
        m_sprite.setPosition(world_to_screen.transformPoint({pos.x, pos.y}));
        m_outline_sprite.setPosition(m_sprite.getPosition());
        m_collider.position = { pos.x, pos.y };
    }
    m_sprite.update(shmy::core::Time::deltatime());
}

