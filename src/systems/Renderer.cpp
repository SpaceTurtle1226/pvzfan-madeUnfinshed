#include "Renderer.hpp"
#include "EntityManager.hpp"
#include "entities/Plant.hpp"
#include "entities/Zombie.hpp"
#include "entities/Projectile.hpp"
#include "entities/SunToken.hpp"
#include "core/GameState.hpp"

bool Renderer::init() {
    sf::ContextSettings settings;
    settings.antialiasingLevel = 8;
    window.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Garden Defenders", sf::Style::Default, settings);
    window.setFramerateLimit(TARGET_FPS);
    
    if (!font.loadFromFile("assets/fonts/arial.ttf")) {
        // Try alternative path
        if (!font.loadFromFile("arial.ttf")) {
            // Create fallback font
        }
    }
    
    initialized = true;
    return initialized;
}

void Renderer::beginFrame() {
    window.clear(sf::Color(50, 150, 50));
}

void Renderer::endFrame() {
    window.display();
}

void Renderer::shutdown() {
    window.close();
    initialized = false;
}

void Renderer::drawGrid() {
    sf::RectangleShape tile(sf::Vector2f(TILE_SIZE - 2, TILE_SIZE - 2));
    tile.setOutlineThickness(1);
    tile.setOutlineColor(sf::Color(30, 100, 30));
    
    for (int row = 0; row < GRID_ROWS; ++row) {
        for (int col = 0; col < GRID_COLS; ++col) {
            tile.setPosition(GRID_OFFSET_X + col * TILE_SIZE + 1, GRID_OFFSET_Y + row * TILE_SIZE + 1);
            tile.setFillColor(sf::Color(60, 120, 60));
            window.draw(tile);
        }
    }
}

void Renderer::drawPlant(const Plant* plant) {
    if (!plant || !plant->isAlive()) return;
    
    sf::RectangleShape shape(sf::Vector2f(TILE_SIZE - 10, TILE_SIZE - 10));
    shape.setPosition(plant->x + 5, plant->y + 5);
    
    switch (plant->type) {
        case PlantType::Shooter: shape.setFillColor(sf::Color(100, 200, 100)); break;
        case PlantType::Producer: shape.setFillColor(sf::Color(255, 215, 0)); break;
        case PlantType::Wall: shape.setFillColor(sf::Color(139, 69, 19)); break;
        case PlantType::Bomber: shape.setFillColor(sf::Color(220, 20, 60)); break;
    }
    
    window.draw(shape);
    
    // Draw health bar
    if (plant->hp < plant->maxHp) {
        sf::RectangleShape hpBg(sf::Vectorf(TILE_SIZE - 20, 5));
        hpBg.setPosition(plant->x + 10, plant->y + 5);
        hpBg.setFillColor(sf::Color(50, 50, 50));
        window.draw(hpBg);
        
        sf::RectangleShape hpFg(sf::Vectorf((TILE_SIZE - 20) * plant->hpPercent(), 5));
        hpFg.setPosition(plant->x + 10, plant->y + 5);
        hpFg.setFillColor(sf::Color(255, 0, 0));
        window.draw(hpFg);
    }
}

void Renderer::drawZombie(const Zombie* zombie) {
    if (!zombie || !zombie->isAlive()) return;
    
    sf::RectangleShape shape(sf::Vector2f(TILE_SIZE - 10, TILE_SIZE - 10));
    shape.setPosition(zombie->x + 5, zombie->y + 5);
    
    switch (zombie->type) {
        case ZombieType::Basic: shape.setFillColor(sf::Color(100, 150, 100)); break;
        case ZombieType::Armored: shape.setFillColor(sf::Color(128, 128, 128)); break;
        case ZombieType::Heavy: shape.setFillColor(sf::Color(139, 90, 43)); break;
        case ZombieType::Jumper: shape.setFillColor(sf::Color(75, 0, 130)); break;
        case ZombieType::Boss: shape.setFillColor(sf::Color(80, 0, 0)); break;
    }
    
    window.draw(shape);
    
    if (zombie->hp < zombie->maxHp) {
        sf::RectangleShape hpBg(sf::Vector2f(TILE_SIZE - 20, 5));
        hpBg.setPosition(zombie->x + 10, zombie->y + 5);
        hpBg.setFillColor(sf::Color(50, 50, 50));
        window.draw(hpBg);
        
        sf::RectangleShape hpFg(sf::Vector2f((TILE_SIZE - 20) * zombie->hpPercent(), 5));
        hpFg.setPosition(zombie->x + 10, zombie->y + 5);
        hpFg.setFillColor(sf::Color(255, 0, 0));
        window.draw(hpFg);
    }
}

void Renderer::drawProjectile(const Projectile* projectile) {
    if (!projectile) return;
    
    sf::CircleShape circle(8);
    circle.setOrigin(8, 8);
    circle.setPosition(projectile->x + 10, projectile->y + 10);
    circle.setFillColor(sf::Color(255, 255, 0));
    window.draw(circle);
}

void Renderer::drawSunToken(const SunToken* token) {
    if (!token || token->isCollected) return;
    
    sf::CircleShape circle(20);
    circle.setOrigin(20, 20);
    circle.setPosition(token->x + 20, token->y + 20);
    circle.setFillColor(sf::Color(255, 215, 0));
    circle.setOutlineThickness(2);
    circle.setOutlineColor(sf::Color(255, 140, 0));
    window.draw(circle);
}

void Renderer::drawUI(int sun, int stage, int hp) {
    // Sun counter
    sf::Text sunText;
    sunText.setFont(font);
    sunText.setString("Sun: " + std::to_string(sun));
    sunText.setCharacterSize(24);
    sunText.setFillColor(sf::Color::White);
    sunText.setPosition(20, 20);
    window.draw(sunText);
    
    // Stage counter
    sf::Text stageText;
    stageText.setFont(font);
    stageText.setString("Stage: " + std::to_string(stage));
    stageText.setCharacterSize(24);
    stageText.setFillColor(sf::Color::White);
    stageText.setPosition(20, 50);
    window.draw(stageText);
    
    // Home HP
    sf::Text hpText;
    hpText.setFont(font);
    hpText.setString("Home HP: " + std::to_string(hp));
    hpText.setCharacterSize(24);
    hpText.setFillColor(sf::Color::Red);
    hpText.setPosition(WINDOW_WIDTH - 180, 20);
    window.draw(hpText);
}

void Renderer::drawMenu() {
    sf::RectangleShape overlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 150));
    window.draw(overlay);
    
    sf::Text title;
    title.setFont(font);
    title.setString("GARDEN DEFENDERS");
    title.setCharacterSize(48);
    title.setFillColor(sf::Color::White);
    title.setPosition(WINDOW_WIDTH / 2 - 200, WINDOW_HEIGHT / 2 - 100);
    window.draw(title);
    
    sf::Text start;
    start.setFont(font);
    start.setString("Press SPACE to Start");
    start.setCharacterSize(28);
    start.setFillColor(sf::Color::Yellow);
    start.setPosition(WINDOW_WIDTH / 2 - 130, WINDOW_HEIGHT / 2 + 20);
    window.draw(start);
}

void Renderer::drawVictory() {
    sf::RectangleShape overlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 100, 0, 180));
    window.draw(overlay);
    
    sf::Text text;
    text.setFont(font);
    text.setString("VICTORY!");
    text.setCharacterSize(64);
    text.setFillColor(sf::Color::Yellow);
    text.setPosition(WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT / 2 - 50);
    window.draw(text);
}

void Renderer::drawGameOver() {
    sf::RectangleShape overlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(100, 0, 0, 180));
    window.draw(overlay);
    
    sf::Text text;
    text.setFont(font);
    text.setString("GAME OVER");
    text.setCharacterSize(64);
    text.setFillColor(sf::Color::Red);
    text.setPosition(WINDOW_WIDTH / 2 - 160, WINDOW_HEIGHT / 2 - 50);
    window.draw(text);
}
