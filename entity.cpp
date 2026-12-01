#include "entity.hpp"
#include <utility>

// Constructor
Entity::Entity(std::unique_ptr<sf::Shape> shp)
    : _shape(std::move(shp)),
    _position(0.f, 0.f) {
}

// Return current position
sf::Vector2f Entity::get_position() const {

    return _position;
}

// Change entity position
void Entity::set_position(
    const sf::Vector2f& pos
) {

    _position = pos;

    _shape->setPosition(_position);
}

// Move entity
void Entity::move(const sf::Vector2f& pos) {

    set_position(_position + pos);
}

// Default update function
void Entity::update(const float& dt) {

    // Shared entity logic will go here
}