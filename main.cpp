#include "game_parameters.hpp"
#include "game_system.hpp"
#include "scenes.hpp"
#include <iostream>
#include <exception>

using param = Parameters;

int main() {

    try {

        // Create maze scene
        Scenes::maze =
            std::make_shared<MazeScene>();

        // Create ending scene
        Scenes::end =
            std::make_shared<EndScene>();

        // Select first maze
        std::static_pointer_cast<MazeScene>(
            Scenes::maze
        )->set_file_path(param::maze_1);

        // Load maze scene
        Scenes::maze->load();

        // Set active scene
        GameSystem::set_active_scene(
            Scenes::maze
        );

        // Start game
        GameSystem::start(
            param::game_width,
            param::game_height,
            "Tile Maze",
            static_cast<float>(param::time_step)
        );
    }
    catch (const std::exception& error) {

        std::cerr << error.what() << std::endl;

        return 1;
    }

    return 0;
}