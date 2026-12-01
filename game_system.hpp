#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>

// Forward declarations
class Scene;
class Entity;


// ====================
// GameSystem class
// ====================

class GameSystem {
public:

    // Prevent GameSystem objects being created
    GameSystem() = delete;

    // Public game system functions
    static void start(
        unsigned int width,
        unsigned int height,
        const std::string& name,
        const float& time_step
    );

    static void clean();
    static void reset();

    static void set_active_scene(
        const std::shared_ptr<Scene>& act_sc
    );

private:

    // Internal game system functions
    static void _init();
    static void _update(const float& dt);
    static void _render(sf::RenderWindow& window);

    // Currently active scene
    static std::shared_ptr<Scene> _active_scene;
};


// ====================
// Scene class
// ====================

class Scene {
public:

    Scene() = default;

    virtual ~Scene() = default;

    virtual void update(const float& dt);

    virtual void render(sf::RenderWindow& window);

    virtual void load() = 0;

    virtual void unload();

    // Return the entity collection
    std::vector<std::shared_ptr<Entity>>& get_entities() {
        return _entities;
    }

protected:

    // Entities belonging to this scene
    std::vector<std::shared_ptr<Entity>> _entities;
};