#include "game_system.hpp"
#include "entity.hpp"

// Define static member
std::shared_ptr<Scene> GameSystem::_active_scene;

// Start the game
void GameSystem::start(
    unsigned int width,
    unsigned int height,
    const std::string& name,
    const float& time_step
) {

    sf::RenderWindow window(
        sf::VideoMode(width, height),
        name
    );

    _init();

    sf::Clock clock;

    while (window.isOpen()) {

        const float dt = clock.restart().asSeconds();

        sf::Event event;

        while (window.pollEvent(event)) {

            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(
            sf::Keyboard::Escape)) {

            window.close();
        }

        if (!window.isOpen()) {
            break;
        }

        _update(dt);

        window.clear();

        _render(window);

        window.display();

        const float remaining =
            time_step -
            clock.getElapsedTime().asSeconds();

        if (remaining > 0.f) {
            sf::sleep(sf::seconds(remaining));
        }
    }

    clean();
}

// Initialise game system
void GameSystem::_init() {
}

// Update active scene
void GameSystem::_update(const float& dt) {

    if (_active_scene) {
        _active_scene->update(dt);
    }
}

// Render active scene
void GameSystem::_render(sf::RenderWindow& window) {

    if (_active_scene) {
        _active_scene->render(window);
    }
}

// Set the active scene
void GameSystem::set_active_scene(
    const std::shared_ptr<Scene>& act_sc
) {

    _active_scene = act_sc;
}

// Reset game
void GameSystem::reset() {

    if (_active_scene) {

        _active_scene->unload();
        _active_scene->load();
    }
}

// Clean game resources
void GameSystem::clean() {

    if (_active_scene) {

        _active_scene->unload();
        _active_scene.reset();
    }
}


// ====================
// Scene implementation
// ====================

// Update all entities
void Scene::update(const float& dt) {

    for (std::shared_ptr<Entity>& ent : _entities) {

        ent->update(dt);
    }
}

// Render all entities
void Scene::render(sf::RenderWindow& window) {

    for (const std::shared_ptr<Entity>& ent : _entities) {

        ent->render(window);
    }
}

// Unload scene
void Scene::unload() {

    _entities.clear();
}