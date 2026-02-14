#pragma once
#include "entities/Entity.hpp"
#include "entities/Plant.hpp"
#include "entities/Zombie.hpp"
#include "entities/Projectile.hpp"
#include "entities/SunToken.hpp"
#include <vector>
#include <memory>
#include <cstdint>

class EntityManager {
public:
    std::vector<std::unique_ptr<Plant>> plants;
    std::vector<std::unique_ptr<Zombie>> zombies;
    std::vector<std::unique_ptr<Projectile>> projectiles;
    std::vector<std::unique_ptr<SunToken>> sunTokens;
    
    uint32_t nextId = 1;
    
    template<typename T>
    T* add(std::unique_ptr<T> entity) {
        if (entity) {
            entity->id = nextId++;
            return entity.get();
        }
        return nullptr;
    }
    
    void updateAll(float dt);
    void cleanup();
    void clear();
    
    Plant* getPlantAt(int row, int col) const;
    std::vector<Zombie*> getZombiesInLane(int lane) const;
    
    template<typename T>
    std::vector<T*> getAll() {
        std::vector<T*> result;
        // This would need specialization for each type
        return result;
    }
};
