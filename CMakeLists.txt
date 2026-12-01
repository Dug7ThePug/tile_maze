cmake_minimum_required(VERSION 3.11)
project(tile_maze)

# Require modern C++
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#### Setup Directories ####

set(OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})

#### External Dependencies ####

add_subdirectory("lib/SFML")

set(SFML_INCS "lib/SFML/include")

link_directories("${CMAKE_BINARY_DIR}/lib/SFML/lib")

#### Level System Library ####

add_library(tile_level STATIC
    tile_level_loader/level_system.hpp
    tile_level_loader/level_system.cpp
)

target_include_directories(tile_level PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/tile_level_loader"
)

target_link_libraries(tile_level PUBLIC sfml-graphics)

#### Tile Maze ####

add_executable(tile_maze
    main.cpp
    game_parameters.hpp
    game_system.hpp
    game_system.cpp
    entity.hpp
    entity.cpp
    player.hpp
    player.cpp
    scenes.hpp
    scenes.cpp
)

target_include_directories(tile_maze PRIVATE ${SFML_INCS})

target_link_libraries(tile_maze PRIVATE
    tile_level
    sfml-graphics
)

#### Copy Runtime Resources ####

add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${PROJECT_SOURCE_DIR}/assets"
    "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets"
)

add_dependencies(tile_maze copy_resources)

#### Working Directory ####

set_target_properties(tile_maze PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
)