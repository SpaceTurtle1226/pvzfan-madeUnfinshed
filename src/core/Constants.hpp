#pragma once
#include <string>

// Window configuration
constexpr int WINDOW_WIDTH = 1200;
constexpr int WINDOW_HEIGHT = 700;
constexpr int TARGET_FPS = 60;

// Grid configuration
constexpr int GRID_ROWS = 5;
constexpr int GRID_COLS = 9;
constexpr int TILE_SIZE = 80;
constexpr int GRID_OFFSET_X = 220;
constexpr int GRID_OFFSET_Y = 100;

// Game timing
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;
constexpr float MAX_DELTA_TIME = 0.1f;

// Game limits
constexpr int MAX_STAGES = 100;
constexpr int INITIAL_SUN = 150;

// Plant types enum
enum class PlantType {
    Shooter,
    Producer,
    Wall,
    Bomber
};

// Zombie types enum
enum class ZombieType {
    Basic,
    Armored,
    Heavy,
    Jumper,
    Boss
};
