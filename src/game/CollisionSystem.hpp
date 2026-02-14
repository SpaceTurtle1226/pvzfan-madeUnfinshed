#pragma once
#include "systems/EntityManager.hpp"
#include "entities/Zombie.hpp"
#include "entities/Plant.hpp"
#include "entities/Projectile.hpp"
#include "entities/SunToken.hpp"

class CollisionSystem {
public:
    void update(EntityManager& em);
    void checkProjectileZombieCollisions(EntityManager& em);
    void checkZombiePlantCollisions(EntityManager& em);
    void checkSunTokenCollection(EntityManager& em, int mouseX, int mouseY);
};
