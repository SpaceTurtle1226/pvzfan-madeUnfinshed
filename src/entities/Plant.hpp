#pragma once
#include "Entity.hpp"
#include "core/Constants.hpp"
#include <map>
#include <memory>

struct PlantStats {
    int hp;
    int cost;
    int damage;
    float attackRate;
    float produceRate;
    int sunProduce;
    std::string name;
    
    static const std::map<PlantType, PlantStats>& getAll() {
        static const std::map<PlantType, PlantStats> stats = {
            {PlantType::Shooter,  {100, 100, 20,  1.4f, 0.0f, 0,   "SproutShooter"}},
            {PlantType::Producer, {100, 50,  0,   0.0f, 10.0f, 25,  "SunFlower"}},
            {PlantType::Wall,     {400, 50,  0,   0.0f, 0.0f, 0,   "ThornWall"}},
            {PlantType::Bomber,   {100, 150, 1800, 0.0f, 0.0f, 0,   "CherryBoom"}}
        };
        return stats;
    }
};

class Plant : public Entity {
public:
    PlantType type;
    int row = 0, col = 0;
    int lane = 0;
    float attackTimer = 0;
    float produceTimer = 0;
    float cooldownTimer = 0;
    bool shouldAttack = false;
    bool shouldProduce = false;
    
    static std::unique_ptr<Plant> create(PlantType type, int row, int col);
    Plant() : type(PlantType::Shooter) {}
    void update(float dt) override;
    float getWorldX() const;
    float getWorldY() const;
};
