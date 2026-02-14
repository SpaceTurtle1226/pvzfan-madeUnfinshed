#pragma once
#include "Entity.hpp"
#include "core/Constants.hpp"
#include <memory>

class SunToken : public Entity {
public:
    float lifetime = 8.0f;
    float timer = 0;
    bool isCollected = false;
    bool isDropping = true;
    float targetY = 0;
    float dropSpeed = 200.0f;
    
    static std::unique_ptr<SunToken> create(float targetX, float targetY);
    SunToken() { x = -100; y = -100; }
    void update(float dt) override;
};
