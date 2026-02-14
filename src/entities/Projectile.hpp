#pragma once
#include "Entity.hpp"
#include "core/Constants.hpp"
#include <memory>

class Projectile : public Entity {
public:
    int damage = 0;
    float speed = 400.0f;
    int lane = 0;
    
    static std::unique_ptr<Projectile> create(int lane);
    Projectile() { x = -100; y = -100; }
    void update(float dt) override;
    float getCenterX() const;
    float getCenterY() const;
};
