#ifndef SUDOKUGAME_H
#define SUDOKUGAME_H

#include <SFML/Graphics.hpp>  // For sf::RenderWindow, sf::Text, sf::Font, etc.
#include <array>              // For std::array
#include "Cell.h"             // Our Cell class

// SudokuGame is responsible for:
//  - Storing and managing the 9x9 grid of Cells
//  - Handling mouse clicks (selecting a cell)
//  - Drawing the board, highlight, and now the numbers
class SudokuGame {
public:
    // Standard Sudoku is 9x9.
    static constexpr int GRID_SIZE = 9;

    // Constructor: sets up the initial puzzle and loads the font.
    SudokuGame();

    // Handle a mouse click at window coordinates (mouseX, mouseY).
    void handleClick(int mouseX, int mouseY);

    // Handle keyboard input for entering numbers
    void handleNumberInput(sf::Keyboard::Key key);

    // Draw the entire board onto the given window.
    void render(sf::RenderWindow& window);

private:
    // Which cell is currently selected (-1 means "nothing selected").
    int selectedRow = -1;
    int selectedCol = -1;

    // The Sudoku grid: grid[row][col].
    std::array<std::array<Cell, GRID_SIZE>, GRID_SIZE> grid;

    // Font used to draw the numbers on the board.
    sf::Font font;

    // Keep track of whether the font loaded successfully.
    // If not, we will skip drawing text.
    bool fontLoaded = false;

public:
    // Layout constants: how big each cell is, and where to place the board.
    static constexpr float CELL_SIZE     = 60.0f;
    static constexpr float GRID_OFFSET_X = 100.0f;
    static constexpr float GRID_OFFSET_Y = 50.0f;
    bool isValidPlacement(int row, int col, int number);
};

#endif // SUDOKUGAME_H