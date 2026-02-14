#include "Plant.hpp"
#include "core/Constants.hpp"

std::unique_ptr<Plant> Plant::create(PlantType type, int row, int col) {
    const auto& statsMap = PlantStats::getAll();
    auto it = statsMap.find(type);
    if (it == statsMap.end()) return nullptr;
    
    auto plant = std::make_unique<Plant>();
    plant->type = type;
    plant->row = row;
    plant->col = col;
    plant->lane = row;
    plant->hp = it->second.hp;
    plant->maxHp = it->second.hp;
    plant->x = GRID_OFFSET_X + (col * TILE_SIZE);
    plant->y = GRID_OFFSET_Y + (row * TILE_SIZE);
    return plant;
}

float Plant::getWorldX() const { return GRID_OFFSET_X + (col * TILE_SIZE); }
float Plant::getWorldY() const { return GRID_OFFSET_Y + (row * TILE_SIZE); }

void Plant::update(float dt) {
    const auto& stats = PlantStats::getAll().at(type);
    if (cooldownTimer > 0) cooldownTimer -= dt;
    
    switch (type) {
        case PlantType::Shooter:
            attackTimer += dt;
            if (attackTimer >= stats.attackRate) { attackTimer = 0; shouldAttack = true; }
            break;
        case PlantType::Producer:
            produceTimer += dt;
            if (produceTimer >= stats.produceRate) { produceTimer = 0; shouldProduce = true; }
            break;
        default: break;
    }
}
