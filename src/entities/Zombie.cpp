#include "Zombie.hpp"
#include "core/Constants.hpp"

std::unique_ptr<Zombie> Zombie::create(ZombieType type, int lane) {
    const auto& statsMap = ZombieStats::getAll();
    auto it = statsMap.find(type);
    if (it == statsMap.end()) return nullptr;
    
    auto zombie = std::make_unique<Zombie>();
    zombie->type = type;
    zombie->lane = lane;
    zombie->speed = it->second.speed;
    zombie->hp = it->second.hp;
    zombie->maxHp = it->second.hp;
    zombie->x = WINDOW_WIDTH + 50.0f;
    zombie->y = GRID_OFFSET_Y + (lane * TILE_SIZE);
    return zombie;
}

float Zombie::getCenterX() const { return x + (TILE_SIZE / 2.0f); }
float Zombie::getCenterY() const { return y + (TILE_SIZE / 2.0f); }

void Zombie::update(float dt) {
    if (isEating) {
        attackTimer += dt;
    } else {
        x -= speed * dt;
    }
    
    if (x < -50) {
        hasReachedEnd = true;
    }
}
