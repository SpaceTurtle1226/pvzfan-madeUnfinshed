#pragma once

enum class GameState {
    Loading,
    Menu,
    Playing,
    Paused,
    Victory,
    GameOver
};

inline const char* toString(GameState state) {
    switch (state) {
        case GameState::Loading: return "Loading";
        case GameState::Menu: return "Menu";
        case GameState::Playing: return "Playing";
        case GameState::Paused: return "Paused";
        case GameState::Victory: return "Victory";
        case GameState::GameOver: return "GameOver";
        default: return "Unknown";
    }
}
