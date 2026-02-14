#include "SunToken.hpp"

std::unique_ptr<SunToken> SunToken::create(float targetX, float targetY) {
    auto token = std::make_unique<SunToken>();
    token->x = targetX;
    token->y = -50.0f;
    token->targetY = targetY;
    token->hp = 25;
    token->maxHp = 25;
    token->lifetime = 8.0f;
    token->timer = 0;
    return token;
}

void SunToken::update(float dt) {
    timer += dt;
    
    if (timer >= lifetime) {
        markedForDeletion = true;
        return;
    }
    
    if (isDropping) {
        y += dropSpeed * dt;
        if (y >= targetY) {
            y = targetY;
            isDropping = false;
        }
    }
}
