#pragma once
#include "entities/Zombie.hpp"
#include <vector>
#include <memory>

struct WaveData {
    int stage;
    int zombieCount;
    float spawnInterval;
    ZombieType zombieType;
    float delayBeforeWave;
};

class WaveManager {
public:
    std::vector<WaveData> waves;
    int currentStage = 0;
    int zombiesSpawned = 0;
    int zombiesKilled = 0;
    float spawnTimer = 0;
    float waveDelayTimer = 0;
    bool waveActive = false;
    bool waveComplete = false;
    
    WaveManager();
    void init();
    void update(float dt);
    bool shouldSpawnZombie() const;
    ZombieType getCurrentZombieType() const;
    int getRemainingZombies() const;
    void onZombieKilled();
    void advanceStage();
    void reset();
};
