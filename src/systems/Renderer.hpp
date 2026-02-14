#pragma once
#include <SFML/Graphics.hpp>
#include "core/Constants.hpp"
#include "EntityManager.hpp"

class Renderer {
public:
    sf::RenderWindow window;
    sf::Font font;
    bool initialized = false;
    
    bool init();
    void beginFrame();
    void endFrame();
    void shutdown();
    
    void drawGrid();
    void drawPlant(const class Plant* plant);
    void drawZombie(const class Zombie* zombie);
    void drawProjectile(const class Projectile* projectile);
    void drawSunToken(const class SunToken* token);
    void drawUI(int sun, int stage, int hp);
    void drawMenu();
    void drawVictory();
    void drawGameOver();
};
