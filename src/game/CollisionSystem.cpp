#include "CollisionSystem.hpp"
#include "core/Utils.hpp"

void CollisionSystem::update(EntityManager& em) {
    checkProjectileZombieCollisions(em);
    checkZombiePlantCollisions(em);
}

void CollisionSystem::checkProjectileZombieCollisions(EntityManager& em) {
    for (auto& proj : em.projectiles) {
        if (!proj || proj->markedForDeletion) continue;
        
        for (auto& zombie : em.zombies) {
            if (!zombie || !zombie->isAlive()) continue;
            
            float projX = proj->getCenterX();
            float projY = proj->getCenterY();
            float zombieX = zombie->getCenterX();
            float zombieY = zombie->getCenterY();
            
            if (circleCollision(projX, projY, 15.0f, zombieX, zombieY, 30.0f)) {
                zombie->takeDamage(proj->damage);
                proj->markedForDeletion = true;
                
                if (!zombie->isAlive()) {
                    zombie->markedForDeletion = true;
                }
                break;
            }
        }
    }
}

void CollisionSystem::checkZombiePlantCollisions(EntityManager& em) {
    for (auto& zombie : em.zombies) {
        if (!zombie || !zombie->isAlive() || zombie->isEating) continue;
        
        for (auto& plant : em.plants) {
            if (!plant || !plant->isAlive()) continue;
            
            float zombieRight = zombie->x + TILE_SIZE;
            float plantLeft = plant->x;
            
            if (zombie->lane == plant->lane && zombieRight > plantLeft && zombie->x < plant->x + TILE_SIZE) {
                zombie->isEating = true;
                const auto& stats = PlantStats::getAll().at(plant->type);
                plant->takeDamage(stats.damage);
                
                if (!plant->isAlive()) {
                    plant->markedForDeletion = true;
                    zombie->isEating = false;
                }
                break;
            }
        }
        
        if (!zombie->isEating) {
            // Check if zombie reached the house
            if (zombie->x < 50) {
                zombie->markedForDeletion = true;
            }
        }
    }
}

void CollisionSystem::checkSunTokenCollection(EntityManager& em, int mouseX, int mouseY) {
    for (auto& token : em.sunTokens) {
        if (!token || token->isCollected || token->isDropping) continue;
        
        float tokenCenterX = token->x + 20;
        float tokenCenterY = token->y + 20;
        
        if (circleCollision(static_cast<float>(mouseX), static_cast<float>(mouseY), 10.0f,
                           tokenCenterX, tokenCenterY, 25.0f)) {
            token->isCollected = true;
            token->markedForDeletion = true;
        }
    }
}
