#pragma once

#include <string>
#include "game_system.hpp"

// ====================
// Maze scene
// ====================

class MazeScene : public Scene {
public:

    MazeScene() = default;

    void update(const float& dt) override;
    void render(sf::RenderWindow& window) override;
    void load() override;

    void reset();

    void set_file_path(
        const std::string& file_path
    );

private:

    // Current maze file
    std::string _file_path;

    // Total completion time
    float _elapsed_time = 0.f;
};


// ====================
// Ending scene
// ====================

class EndScene : public Scene {
public:

    EndScene() = default;

    void load() override;

    void render(sf::RenderWindow& window) override;

    void set_completion_time(float time);

private:

    // Ending screen resources
    sf::Font _font;
    sf::Text _win_text;

    float _completion_time = 0.f;
};


// ====================
// Available scenes
// ====================

struct Scenes {

    static std::shared_ptr<Scene> maze;

    static std::shared_ptr<Scene> end;
};