#include "WaveManager.hpp"
#include "core/Constants.hpp"

WaveManager::WaveManager() {
    init();
}

void WaveManager::init() {
    waves.clear();
    
    // Generate waves for stages 1-100
    for (int stage = 1; stage <= MAX_STAGES; ++stage) {
        WaveData wave;
        wave.stage = stage;
        
        // Increase difficulty with stage
        wave.zombieCount = 5 + (stage * 2);
        wave.spawnInterval = std::max(1.0f, 3.0f - (stage * 0.02f));
        
        // Determine zombie type based on stage
        if (stage >= 20 && stage % 10 == 0) {
            wave.zombieType = ZombieType::Boss;
        } else if (stage >= 15) {
            wave.zombieType = static_cast<ZombieType>((stage % 5));
        } else if (stage >= 10) {
            wave.zombieType = static_cast<ZombieType>((stage % 4));
        } else if (stage >= 5) {
            wave.zombieType = static_cast<ZombieType>((stage % 3));
        } else {
            wave.zombieType = ZombieType::Basic;
        }
        
        wave.delayBeforeWave = 5.0f + (stage * 0.5f);
        waves.push_back(wave);
    }
    
    reset();
}

void WaveManager::update(float dt) {
    if (currentStage >= MAX_STAGES) {
        waveComplete = true;
        return;
    }
    
    if (!waveActive) {
        waveDelayTimer -= dt;
        if (waveDelayTimer <= 0) {
            waveActive = true;
            zombiesSpawned = 0;
        }
        return;
    }
    
    if (zombiesSpawned < waves[currentStage].zombieCount) {
        spawnTimer -= dt;
        if (spawnTimer <= 0) {
            zombiesSpawned++;
            spawnTimer = waves[currentStage].spawnInterval;
        }
    }
    
    if (zombiesSpawned >= waves[currentStage].zombieCount && zombiesKilled >= zombiesSpawned) {
        advanceStage();
    }
}

bool WaveManager::shouldSpawnZombie() const {
    if (!waveActive || currentStage >= MAX_STAGES) return false;
    return zombiesSpawned < waves[currentStage].zombieCount;
}

ZombieType WaveManager::getCurrentZombieType() const {
    if (currentStage >= MAX_STAGES) return ZombieType::Basic;
    return waves[currentStage].zombieType;
}

int WaveManager::getRemainingZombies() const {
    if (currentStage >= MAX_STAGES) return 0;
    return waves[currentStage].zombieCount - zombiesSpawned + zombiesKilled;
}

void WaveManager::onZombieKilled() {
    zombiesKilled++;
}

void WaveManager::advanceStage() {
    currentStage++;
    zombiesSpawned = 0;
    zombiesKilled = 0;
    waveActive = false;
    spawnTimer = 0;
    waveDelayTimer = waves[currentStage].delayBeforeWave;
}

void WaveManager::reset() {
    currentStage = 0;
    zombiesSpawned = 0;
    zombiesKilled = 0;
    spawnTimer = 0;
    waveDelayTimer = waves[0].delayBeforeWave;
    waveActive = false;
    waveComplete = false;
}
