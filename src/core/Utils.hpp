#pragma once
#include <cmath>

// Math utilities
inline float distanceSquared(float ax, float ay, float bx, float by) {
    float dx = ax - bx;
    float dy = ay - by;
    return dx * dx + dy * dy;
}

inline float distance(float ax, float ay, float bx, float by) {
    return std::sqrt(distanceSquared(ax, ay, bx, by));
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float clamp(float value, float minVal, float maxVal) {
    return std::max(minVal, std::min(maxVal, value));
}

inline int clampInt(int value, int minVal, int maxVal) {
    return std::max(minVal, std::min(maxVal, value));
}

// Collision utilities
inline bool circleCollision(float ax, float ay, float radiusA, float bx, float by, float radiusB) {
    return distance(ax, ay, bx, by) < (radiusA + radiusB);
}

inline bool rectCollision(float ax, float ay, float aw, float ah, float bx, float by, float bw, float bh) {
    return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

inline bool pointInRect(float px, float py, float rx, float ry, float rw, float rh) {
    return px >= rx && px <= rx + rw && py >= ry && py <= ry + rh;
}

// Random utilities
inline float randomFloat(float minVal, float maxVal) {
    return minVal + (static_cast<float>(rand() % 10001) / 10000.0f) * (maxVal - minVal);
}

inline int randomInt(int minVal, int maxVal) {
    return minVal + (rand() % (maxVal - minVal + 1));
}
