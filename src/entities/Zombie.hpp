#pragma once
#include "Entity.hpp"
#include "core/Constants.hpp"
#include <map>
#include <memory>

struct ZombieStats {
    int hp;
    int damage;
    float speed;
    float attackRate;
    int sunReward;
    std::string name;
    
    static const std::map<ZombieType, ZombieStats>& getAll() {
        static const std::map<ZombieType, ZombieStats> stats = {
            {ZombieType::Basic,    {100, 10,  30.0f, 1.0f, 50,  "Zombie"}},
            {ZombieType::Armored, {250, 15,  25.0f, 1.0f, 75,  "Buckethead"}},
            {ZombieType::Heavy,   {400, 25,  15.0f, 1.5f, 100, "Conehead"}},
            {ZombieType::Jumper,  {150, 20,  40.0f, 0.8f, 75,  "Pole"}},
            {ZombieType::Boss,    {1000, 50, 20.0f, 2.0f, 200, "Gargantuar"}}
        };
        return stats;
    }
};

class Zombie : public Entity {
public:
    ZombieType type = ZombieType::Basic;
    int lane = 0;
    float speed = 0;
    float attackTimer = 0;
    bool isEating = false;
    bool hasReachedEnd = false;
    
    static std::unique_ptr<Zombie> create(ZombieType type, int lane);
    Zombie() : type(ZombieType::Basic) {}
    void update(float dt) override;
    float getCenterX() const;
    float getCenterY() const;
};
