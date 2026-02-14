#include "Projectile.hpp"
#include "core/Constants.hpp"

std::unique_ptr<Projectile> Projectile::create(int lane) {
    auto projectile = std::make_unique<Projectile>();
    projectile->damage = 20;
    projectile->lane = lane;
    projectile->hp = 1;
    projectile->maxHp = 1;
    projectile->x = GRID_OFFSET_X + TILE_SIZE;
    projectile->y = GRID_OFFSET_Y + (lane * TILE_SIZE) + (TILE_SIZE / 2.0f);
    return projectile;
}

float Projectile::getCenterX() const { return x + 10.0f; }
float Projectile::getCenterY() const { return y + 10.0f; }

void Projectile::update(float dt) {
    x += speed * dt;
    if (x > WINDOW_WIDTH + 50) {
        markedForDeletion = true;
    }
}
