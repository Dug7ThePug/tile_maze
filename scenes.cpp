#include "scenes.hpp"
#include "player.hpp"
#include "game_parameters.hpp"
#include "level_system.hpp"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

using param = Parameters;
using ls = LevelSystem;
using gs = GameSystem;

// Define shared scenes
std::shared_ptr<Scene> Scenes::maze;
std::shared_ptr<Scene> Scenes::end;


// ====================
// MazeScene
// ====================

void MazeScene::load() {

    // Remove previous entities
    _entities.clear();

    // Reset total completion time
    _elapsed_time = 0.f;

    // Create player
    std::shared_ptr<Entity> player =
        std::make_shared<Player>();

    _entities.push_back(player);

    // Load maze and position player
    reset();
}

void MazeScene::reset() {

    // Load the current maze
    ls::load_level(_file_path);

    // Move player to the starting tile
    if (!_entities.empty()) {

        _entities[0]->set_position(
            ls::get_start_position()
        );
    }
}

void MazeScene::set_file_path(
    const std::string& file_path
) {

    _file_path = file_path;
}

void MazeScene::update(const float& dt) {

    // Record elapsed time
    _elapsed_time += dt;

    // Update player movement
    Scene::update(dt);

    // Check that player exists
    if (_entities.empty()) {
        return;
    }

    // Get current player position
    sf::Vector2f position =
        _entities[0]->get_position();

    // Check whether player reached the ending tile
    if (ls::get_tile_at(position) == ls::END) {

        // Check whether we are on the first maze
        if (_file_path == std::string(param::maze_1)) {

            // Switch to second maze
            _file_path = param::maze_2;

            reset();
        }
        else {

            // Access ending scene
            auto end_scene =
                std::static_pointer_cast<EndScene>(
                    Scenes::end
                );

            // Pass completion time to ending scene
            end_scene->set_completion_time(
                _elapsed_time
            );

            // Load ending screen
            end_scene->load();

            // Unload maze scene
            unload();

            // Switch active scene
            gs::set_active_scene(Scenes::end);
        }

        return;
    }
}

void MazeScene::render(sf::RenderWindow& window) {

    // Draw maze
    ls::render(window);

    // Draw player
    Scene::render(window);
}


// ====================
// EndScene
// ====================

void EndScene::set_completion_time(float time) {

    _completion_time = time;
}

void EndScene::load() {

    // Load font
    if (!_font.loadFromFile(param::font_path)) {

        throw std::runtime_error(
            "Failed to load ending screen font"
        );
    }

    // Create completion message
    std::ostringstream message;

    message << "Congratulations!\n\n"
        << "You completed both mazes!\n\n"
        << "Time: "
        << std::fixed
        << std::setprecision(2)
        << _completion_time
        << " seconds";

    // Configure text
    _win_text.setFont(_font);

    _win_text.setString(message.str());

    _win_text.setCharacterSize(param::text_size);

    _win_text.setFillColor(sf::Color::White);

    // Get text dimensions
    sf::FloatRect bounds =
        _win_text.getLocalBounds();

    // Centre text origin
    _win_text.setOrigin(
        bounds.left + bounds.width / 2.f,
        bounds.top + bounds.height / 2.f
    );

    // Position message in middle of screen
    _win_text.setPosition(
        param::game_width / 2.f,
        param::game_height / 2.f
    );
}

void EndScene::render(sf::RenderWindow& window) {

    // Draw completion message
    window.draw(_win_text);
}