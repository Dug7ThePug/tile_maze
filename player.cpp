#include "player.hpp"
#include "level_system.hpp"
#include <cmath>
#include <algorithm>
#include <stdexcept>

using ls = LevelSystem;

// Definitions for C++14 compatibility
constexpr float Player::_radius;
constexpr float Player::_speed;

namespace {

    // Check whether the proposed position is valid
    bool valid_move(sf::Vector2f pos, float radius) {

        try {

            return
                ls::get_tile_at(sf::Vector2f(
                    pos.x - radius, pos.y - radius
                )) != ls::WALL &&

                ls::get_tile_at(sf::Vector2f(
                    pos.x + radius, pos.y - radius
                )) != ls::WALL &&

                ls::get_tile_at(sf::Vector2f(
                    pos.x - radius, pos.y + radius
                )) != ls::WALL &&

                ls::get_tile_at(sf::Vector2f(
                    pos.x + radius, pos.y + radius
                )) != ls::WALL;
        }
        catch (const std::out_of_range&) {

            // Prevent movement outside the maze
            return false;
        }
    }
}

// Constructor
Player::Player()
    : Entity(
        std::make_unique<sf::CircleShape>(_radius)
    ) {

    _shape->setFillColor(sf::Color::Magenta);

    _shape->setOrigin(_radius, _radius);
}

// Update player
void Player::update(const float& dt) {

    sf::Vector2f direction(0.f, 0.f);

    // Move left
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {

        direction.x -= 1.f;
    }

    // Move right
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {

        direction.x += 1.f;
    }

    // Move up
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {

        direction.y -= 1.f;
    }

    // Move down
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {

        direction.y += 1.f;
    }

    // Prevent faster diagonal movement
    if (direction.x != 0.f && direction.y != 0.f) {

        direction /= std::sqrt(2.f);
    }

    // Divide large movements into smaller steps
    const float distance = _speed * dt;

    const int steps = std::max(
        1,
        static_cast<int>(
            std::ceil(distance / (_radius / 2.f))
            )
    );

    sf::Vector2f movement =
        direction * (distance / steps);

    for (int i = 0; i < steps; ++i) {

        // Check horizontal movement
        sf::Vector2f next_x(
            _position.x + movement.x,
            _position.y
        );

        if (valid_move(next_x, _radius)) {

            set_position(next_x);
        }

        // Check vertical movement
        sf::Vector2f next_y(
            _position.x,
            _position.y + movement.y
        );

        if (valid_move(next_y, _radius)) {

            set_position(next_y);
        }
    }

    Entity::update(dt);
}

// Render player
void Player::render(sf::RenderWindow& window) const {

    window.draw(*_shape);
}