#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

class Entity {
public:

    // Constructor accepting an SFML shape
    Entity(std::unique_ptr<sf::Shape> shp);

    // Prevent default construction
    Entity() = delete;

    // Virtual destructor
    virtual ~Entity() = default;

    // Entity functions
    virtual void update(const float& dt);

    virtual void render(
        sf::RenderWindow& window
    ) const = 0;

    // Position functions
    sf::Vector2f get_position() const;

    void set_position(const sf::Vector2f& pos);

    void move(const sf::Vector2f& pos);

protected:

    // Shape belonging to the entity
    std::unique_ptr<sf::Shape> _shape;

    // Entity position
    sf::Vector2f _position;
};