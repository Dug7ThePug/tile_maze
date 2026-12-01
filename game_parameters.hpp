#pragma once

struct Parameters {

    // Game window settings
    static constexpr int game_width = 800;
    static constexpr int game_height = 600;

    // Game timing
    static constexpr float time_step = 1.f / 60.f;

    // Maze file locations
    static constexpr const char* maze_1 =
        "assets/levels/maze_1.txt";

    static constexpr const char* maze_2 =
        "assets/levels/maze_2.txt";

    // Font settings
    static constexpr const char* font_path =
        "assets/fonts/RobotoMono-Regular.ttf";

    static constexpr unsigned int text_size = 30;
};