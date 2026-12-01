#pragma once

#include "entity.hpp"

class Player : public Entity {
public:

    // Constructor
    Player();

    // Player functions
    void update(const float& dt) override;

    void render(
        sf::RenderWindow& window
    ) const override;

private:

    // Player properties
    static constexpr float _radius = 25.f;
    static constexpr float _speed = 200.f;
};