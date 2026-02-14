#pragma once
#include "core/Constants.hpp"
#include <vector>
#include <array>

class GridSystem {
public:
    static constexpr int ROWS = GRID_ROWS;
    static constexpr int COLS = GRID_COLS;
    
    std::array<std::array<bool, COLS>, ROWS> occupied{};
    
    GridSystem() {
        for (auto& row : occupied) {
            row.fill(false);
        }
    }
    
    bool isValidCell(int row, int col) const;
    bool isOccupied(int row, int col) const;
    void occupy(int row, int col, bool value);
    void clear();
    
    static int getCellRow(float worldY);
    static int getCellCol(float worldX);
    static float getCellCenterX(int col);
    static float getCellCenterY(int row);
};
