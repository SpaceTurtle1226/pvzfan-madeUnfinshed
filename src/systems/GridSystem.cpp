#include "GridSystem.hpp"
#include "core/Utils.hpp"

bool GridSystem::isValidCell(int row, int col) const {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}

bool GridSystem::isOccupied(int row, int col) const {
    if (!isValidCell(row, col)) return false;
    return occupied[row][col];
}

void GridSystem::occupy(int row, int col, bool value) {
    if (isValidCell(row, col)) {
        occupied[row][col] = value;
    }
}

void GridSystem::clear() {
    for (auto& row : occupied) {
        row.fill(false);
    }
}

int GridSystem::getCellRow(float worldY) {
    int col = static_cast<int>((worldY - GRID_OFFSET_Y) / TILE_SIZE);
    return clampInt(col, 0, ROWS - 1);
}

int GridSystem::getCellCol(float worldX) {
    int col = static_cast<int>((worldX - GRID_OFFSET_X) / TILE_SIZE);
    return clampInt(col, 0, COLS - 1);
}

float GridSystem::getCellCenterX(int col) {
    return GRID_OFFSET_X + (col * TILE_SIZE) + (TILE_SIZE / 2.0f);
}

float GridSystem::getCellCenterY(int row) {
    return GRID_OFFSET_Y + (row * TILE_SIZE) + (TILE_SIZE / 2.0f);
}
