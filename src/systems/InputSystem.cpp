#include "InputSystem.hpp"
#include "GridSystem.hpp"
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Keyboard.hpp>

void InputSystem::update() {
    sf::Vector2i mousePos = sf::Mouse::getPosition();
    mouseX = mousePos.x;
    mouseY = mousePos.y;
    
    mouseRow = GridSystem::getCellRow(static_cast<float>(mouseY));
    mouseCol = GridSystem::getCellCol(static_cast<float>(mouseX));
    
    leftMousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    leftMouseClicked = false;
    
    spacePressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
    escapePressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Escape);
}

void InputSystem::reset() {
    leftMouseClicked = false;
    spacePressed = false;
    escapePressed = false;
}
