#include "Game.hpp"
#include "entities/Plant.hpp"
#include "entities/Zombie.hpp"
#include "entities/Projectile.hpp"
#include "entities/SunToken.hpp"
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <iostream>

bool Game::init() {
    if (!renderer.init()) {
        return false;
    }
    
    audio.init();
    waveManager.init();
    
    sun = INITIAL_SUN;
    homeHP = 100;
    currentStage = 1;
    isRunning = true;
    
    return true;
}

void Game::run() {
    sf::Clock clock;
    
    while (isRunning && renderer.window.isOpen()) {
        sf::Time elapsed = clock.restart();
        float dt = std::min(elapsed.asSeconds(), MAX_DELTA_TIME);
        
        sf::Event event;
        while (renderer.window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                isRunning = false;
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                input.leftMouseClicked = true;
            }
        }
        
        input.update();
        
        switch (state) {
            case GameState::Menu:
                if (input.spacePressed) {
                    state = GameState::Playing;
                    resetGame();
                }
                break;
                
            case GameState::Playing:
                update(dt);
                handleInput();
                break;
                
            case GameState::Paused:
                if (input.spacePressed) {
                    state = GameState::Playing;
                }
                break;
                
            case GameState::Victory:
            case GameState::GameOver:
                if (input.spacePressed) {
                    state = GameState::Menu;
                }
                break;
                
            default:
                break;
        }
        
        renderFrame();
    }
}

void Game::update(float dt) {
    // Spawn zombies
    spawnZombies();
    
    // Spawn sun tokens
    spawnSun();
    
    // Update wave manager
    waveManager.update(dt);
    
    // Update all entities
    entityManager.updateAll(dt);
    
    // Handle collisions
    collisionSystem.update(entityManager);
    
    // Handle plant placement and actions
    handlePlantPlacement();
    
    // Check sun token collection
    collisionSystem.checkSunTokenCollection(entityManager, input.mouseX, input.mouseY);
    
    // Cleanup dead entities
    entityManager.cleanup();
    
    // Check game state
    checkGameState();
}

void Game::handleInput() {
    // Escape to pause
    if (input.escapePressed) {
        state = GameState::Paused;
    }
    
    // Number keys to select plants
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)) selectedPlant = PlantType::Shooter;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2)) selectedPlant = PlantType::Producer;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3)) selectedPlant = PlantType::Wall;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4)) selectedPlant = PlantType::Bomber;
}

void Game::spawnZombies() {
    if (waveManager.shouldSpawnZombie()) {
        int lane = waveManager.currentStage % GRID_ROWS;
        auto zombie = Zombie::create(waveManager.getCurrentZombieType(), lane);
        if (zombie) {
            entityManager.zombies.push_back(std::move(zombie));
        }
    }
}

void Game::spawnSun() {
    sunSpawnTimer += FIXED_TIMESTEP;
    if (sunSpawnTimer >= 10.0f) {
        sunSpawnTimer = 0;
        float x = static_cast<float>((rand() % (WINDOW_WIDTH - 300)) + 250);
        float y = static_cast<float>((rand() % (WINDOW_HEIGHT - 200)) + 100);
        auto token = SunToken::create(x, y);
        if (token) {
            entityManager.sunTokens.push_back(std::move(token));
        }
    }
}

void Game::handlePlantPlacement() {
    if (!input.leftMouseClicked) return;
    
    int row = input.mouseRow;
    int col = input.mouseCol;
    
    if (!grid.isValidCell(row, col)) return;
    if (grid.isOccupied(row, col)) return;
    
    const auto& stats = PlantStats::getAll().at(selectedPlant);
    if (sun < stats.cost) return;
    
    sun -= stats.cost;
    
    auto plant = Plant::create(selectedPlant, row, col);
    if (plant) {
        entityManager.plants.push_back(std::move(plant));
        grid.occupy(row, col, true);
    }
    
    // Handle plant actions (shooting, producing)
    for (auto& plant : entityManager.plants) {
        if (!plant || !plant->isAlive()) continue;
        
        if (plant->shouldAttack) {
            plant->shouldAttack = false;
            auto projectile = Projectile::create(plant->lane);
            if (projectile) {
                projectile->x = plant->x + TILE_SIZE;
                projectile->y = plant->y + TILE_SIZE / 2;
                entityManager.projectiles.push_back(std::move(projectile));
            }
        }
        
        if (plant->shouldProduce) {
            plant->shouldProduce = false;
            sun += PlantStats::getAll().at(plant->type).sunProduce;
        }
    }
}

void Game::checkGameState() {
    // Check for zombie reaching house
    for (const auto& zombie : entityManager.zombies) {
        if (zombie->hasReachedEnd) {
            homeHP -= 10;
            zombie->markedForDeletion = true;
            
            if (homeHP <= 0) {
                state = GameState::GameOver;
            }
        }
    }
    
    // Check victory
    if (waveManager.waveComplete || waveManager.currentStage >= MAX_STAGES) {
        state = GameState::Victory;
    }
}

void Game::resetGame() {
    entityManager.clear();
    grid.clear();
    waveManager.reset();
    sun = INITIAL_SUN;
    homeHP = 100;
    currentStage = 1;
    sunSpawnTimer = 0;
}

void Game::renderFrame() {
    renderer.beginFrame();
    
    if (state == GameState::Menu) {
        renderer.drawMenu();
    } else {
        renderer.drawGrid();
        
        for (const auto& plant : entityManager.plants) {
            renderer.drawPlant(plant.get());
        }
        
        for (const auto& zombie : entityManager.zombies) {
            renderer.drawZombie(zombie.get());
        }
        
        for (const auto& proj : entityManager.projectiles) {
            renderer.drawProjectile(proj.get());
        }
        
        for (const auto& token : entityManager.sunTokens) {
            renderer.drawSunToken(token.get());
        }
        
        renderer.drawUI(sun, currentStage, homeHP);
        
        if (state == GameState::Paused) {
            renderer.drawMenu();
        } else if (state == GameState::Victory) {
            renderer.drawVictory();
        } else if (state == GameState::GameOver) {
            renderer.drawGameOver();
        }
    }
    
    renderer.endFrame();
}

void Game::shutdown() {
    audio.shutdown();
    renderer.shutdown();
    isRunning = false;
}
