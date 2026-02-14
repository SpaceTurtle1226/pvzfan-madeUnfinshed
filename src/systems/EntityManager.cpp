#include "EntityManager.hpp"
#include "core/Constants.hpp"
#include <algorithm>

void EntityManager::updateAll(float dt) {
    for (auto& plant : plants) {
        if (plant->isActive) plant->update(dt);
    }
    for (auto& zombie : zombies) {
        if (zombie->isActive) zombie->update(dt);
    }
    for (auto& projectile : projectiles) {
        if (projectile->isActive) projectile->update(dt);
    }
    for (auto& token : sunTokens) {
        if (token->isActive) token->update(dt);
    }
}

void EntityManager::cleanup() {
    auto plantIt = std::remove_if(plants.begin(), plants.end(),
        [](const std::unique_ptr<Plant>& p) { return p->markedForDeletion || !p->isAlive(); });
    plants.erase(plantIt, plants.end());
    
    auto zombieIt = std::remove_if(zombies.begin(), zombies.end(),
        [](const std::unique_ptr<Zombie>& z) { return z->markedForDeletion || !z->isAlive(); });
    zombies.erase(zombieIt, zombies.end());
    
    auto projectileIt = std::remove_if(projectiles.begin(), projectiles.end(),
        [](const std::unique_ptr<Projectile>& p) { return p->markedForDeletion || !p->isAlive(); });
    projectiles.erase(projectileIt, projectiles.end());
    
    auto tokenIt = std::remove_if(sunTokens.begin(), sunTokens.end(),
        [](const std::unique_ptr<SunToken>& s) { return s->markedForDeletion; });
    sunTokens.erase(tokenIt, sunTokens.end());
}

void EntityManager::clear() {
    plants.clear();
    zombies.clear();
    projectiles.clear();
    sunTokens.clear();
}

Plant* EntityManager::getPlantAt(int row, int col) const {
    for (const auto& plant : plants) {
        if (plant->row == row && plant->col == col && plant->isAlive()) {
            return plant.get();
        }
    }
    return nullptr;
}

std::vector<Zombie*> EntityManager::getZombiesInLane(int lane) const {
    std::vector<Zombie*> result;
    for (const auto& zombie : zombies) {
        if (zombie->lane == lane && zombie->isAlive()) {
            result.push_back(zombie.get());
        }
    }
    return result;
}
