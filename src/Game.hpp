#pragma once
#include "core/GameState.hpp"
#include "systems/Renderer.hpp"
#include "systems/InputSystem.hpp"
#include "systems/EntityManager.hpp"
#include "systems/GridSystem.hpp"
#include "systems/AudioSystem.hpp"
#include "game/WaveManager.hpp"
#include "game/CollisionSystem.hpp"

class Game {
public:
    Renderer renderer;
    InputSystem input;
    EntityManager entityManager;
    GridSystem grid;
    WaveManager waveManager;
    CollisionSystem collisionSystem;
    AudioSystem audio;
    
    GameState state = GameState::Menu;
    int sun = INITIAL_SUN;
    int homeHP = 100;
    int currentStage = 1;
    PlantType selectedPlant = PlantType::Shooter;
    float sunSpawnTimer = 0;
    bool isRunning = false;
    
    bool init();
    void run();
    void shutdown();
    
private:
    void update(float dt);
    void handleInput();
    void spawnZombies();
    void spawnSun();
    void handlePlantPlacement();
    void checkGameState();
    void resetGame();
    void renderFrame();
};
