#pragma once
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Keyboard.hpp>

class InputSystem {
public:
    int mouseX = 0;
    int mouseY = 0;
    int mouseRow = -1;
    int mouseCol = -1;
    bool leftMousePressed = false;
    bool leftMouseClicked = false;
    bool spacePressed = false;
    bool escapePressed = false;
    
    void update();
    void reset();
};
