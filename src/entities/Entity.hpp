#pragma once
#include <cstdint>

// Forward declarations to avoid circular dependencies
class Renderer;

class Entity {
public:
    uint32_t id = 0;
    float x = 0, y = 0;
    int hp = 0;
    int maxHp = 0;
    bool markedForDeletion = false;
    bool isActive = true;

    virtual ~Entity() = default;
    
    virtual void update(float dt) = 0;
    
    bool isAlive() const { return hp > 0; }
    
    float hpPercent() const { 
        if (maxHp == 0) return 0.0f;
        return static_cast<float>(hp) / static_cast<float>(maxHp);
    }
    
    void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
    }
    
    void heal(int amount) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
    }
};
