# Garden Defenders

A tower defense game built with C++ and SFML.

## Overview

Garden Defenders is a Plants vs Zombies-style tower defense game where players strategically place plants to defend their garden from waves of approaching zombies.

## Features

- **4 Plant Types**: Shooters, Producers, Walls, and Bombers
- **5 Zombie Types**: Basic, Armored, Heavy, Jumper, and Boss
- **100 Stages** with increasing difficulty
- **Grid-based placement** system
- **Resource management** (Sun tokens)

## Requirements

- C++17 compatible compiler
- CMake 3.16+
- SFML 2.6+ (Graphics, Audio, Window, System)

## Building

### Windows (Visual Studio)

```bash
# Using CMake with Visual Studio
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Linux/macOS

```bash
mkdir build
cd build
cmake ..
make
```

## Controls

| Key | Action |
|-----|--------|
| Mouse Click | Place plant |
| 1-4 | Select plant type |
| SPACE | Start game / Continue |
| ESC | Pause game |

## Plant Types

| Plant | Cost | Description |
|-------|------|-------------|
| Shooter | 100 | Shoots projectiles at zombies |
| Producer | 50 | Generates sun over time |
| Wall | 50 | High HP defensive plant |
| Bomber | 150 | Explodes on contact |

## Zombie Types

| Zombie | HP | Speed | Damage |
|--------|-----|-------|--------|
| Basic | 100 | Normal | 10 |
| Armored | 250 | Slow | 15 |
| Heavy | 400 | Very Slow | 25 |
| Jumper | 150 | Fast | 20 |
| Boss | 1000 | Slow | 50 |

## Project Structure

```
src/
├── main.cpp           # Entry point
├── Game.cpp/hpp       # Main game class
├── core/              # Constants, GameState, Utils
├── entities/          # Plant, Zombie, Projectile, SunToken
├── systems/           # EntityManager, GridSystem, Input, Renderer, Audio
└── game/              # WaveManager, CollisionSystem
```

## License

MIT License
