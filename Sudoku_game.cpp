#include "Sudoku_game.h"
#include <iostream>

SudokuGame::SudokuGame() {
    const int puzzle[GRID_SIZE][GRID_SIZE] = {
        {5,3,0,0,7,0,0,0,0},
        {6,0,0,1,9,5,0,0,0},
        {0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},
        {4,0,0,8,0,3,0,0,1},
        {7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},
        {0,0,0,4,1,9,0,0,5},
        {0,0,0,0,8,0,0,7,9}
    };

    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            int value = puzzle[r][c];
            bool fixed = (value != 0);
            grid[r][c] = Cell(value, fixed);
        }
    }

    if (!font.openFromFile("Arial.ttf")) {
        std::cerr << "Failed to load font 'Arial.ttf'. "
                     "Make sure it is in the same folder as the executable.\n";
        fontLoaded = false;
    } else {
        fontLoaded = true;
    }
}

bool SudokuGame::isValidPlacement(int row, int col, int number) {
    // Check row
    for (int c = 0; c < GRID_SIZE; ++c) {
        if (c != col && grid[row][c].getValue() == number) {
            return false;
        }
    }

    // Check column
    for (int r = 0; r < GRID_SIZE; ++r) {
        if (r != row && grid[r][col].getValue() == number) {
            return false;
        }
    }

    // Check 3x3 box
    int boxStartRow = (row / 3) * 3;
    int boxStartCol = (col / 3) * 3;
    for (int r = boxStartRow; r < boxStartRow + 3; ++r) {
        for (int c = boxStartCol; c < boxStartCol + 3; ++c) {
            if ((r != row || c != col) && grid[r][c].getValue() == number) {
                return false;
            }
        }
    }

    return true;
}

void SudokuGame::handleNumberInput(sf::Keyboard::Key key) {
    if (selectedRow < 0 || selectedRow >= GRID_SIZE ||
        selectedCol < 0 || selectedCol >= GRID_SIZE) {
        return;
    }

    if (grid[selectedRow][selectedCol].isFixed()) {
        return;
    }

    if (key >= sf::Keyboard::Key::Num1 && key <= sf::Keyboard::Key::Num9) {
        int number = static_cast<int>(key) - static_cast<int>(sf::Keyboard::Key::Num1) + 1;
        grid[selectedRow][selectedCol].setValue(number);
        grid[selectedRow][selectedCol].setValid(isValidPlacement(selectedRow, selectedCol, number));
    }
    else if (key >= sf::Keyboard::Key::Numpad1 && key <= sf::Keyboard::Key::Numpad9) {
        int number = static_cast<int>(key) - static_cast<int>(sf::Keyboard::Key::Numpad1) + 1;
        grid[selectedRow][selectedCol].setValue(number);
        grid[selectedRow][selectedCol].setValid(isValidPlacement(selectedRow, selectedCol, number));
    }
    else if (key == sf::Keyboard::Key::Backspace || key == sf::Keyboard::Key::Delete) {
        grid[selectedRow][selectedCol].setValue(0);
        grid[selectedRow][selectedCol].setValid(true);
    }
}

void SudokuGame::handleClick(int mouseX, int mouseY) {
    float localX = static_cast<float>(mouseX) - GRID_OFFSET_X;
    float localY = static_cast<float>(mouseY) - GRID_OFFSET_Y;

    if (localX >= 0.0f && localY >= 0.0f &&
        localX < GRID_SIZE * CELL_SIZE &&
        localY < GRID_SIZE * CELL_SIZE) {
        selectedCol = static_cast<int>(localX / CELL_SIZE);
        selectedRow = static_cast<int>(localY / CELL_SIZE);
    } else {
        selectedRow = -1;
        selectedCol = -1;
    }
}

void SudokuGame::render(sf::RenderWindow& window) {
    sf::RectangleShape boardBackground(
        sf::Vector2f(GRID_SIZE * CELL_SIZE, GRID_SIZE * CELL_SIZE)
    );
    boardBackground.setPosition(sf::Vector2f(GRID_OFFSET_X, GRID_OFFSET_Y));
    boardBackground.setFillColor(sf::Color(20, 20, 20));
    window.draw(boardBackground);

    if (selectedRow >= 0 && selectedRow < GRID_SIZE &&
        selectedCol >= 0 && selectedCol < GRID_SIZE) {
        sf::RectangleShape highlight(sf::Vector2f(CELL_SIZE, CELL_SIZE));
        float x = GRID_OFFSET_X + selectedCol * CELL_SIZE;
        float y = GRID_OFFSET_Y + selectedRow * CELL_SIZE;
        highlight.setPosition(sf::Vector2f(x, y));
        highlight.setFillColor(sf::Color(255, 255, 0, 80));
        window.draw(highlight);
    }

    for (int i = 0; i <= GRID_SIZE; ++i) {
        sf::RectangleShape lineH;
        float thicknessH = (i % 3 == 0) ? 3.0f : 1.0f;
        lineH.setSize(sf::Vector2f(GRID_SIZE * CELL_SIZE, thicknessH));
        lineH.setFillColor(sf::Color::White);
        float lineHX = GRID_OFFSET_X;
        float lineHY = GRID_OFFSET_Y + i * CELL_SIZE - thicknessH / 2.0f;
        lineH.setPosition(sf::Vector2f(lineHX, lineHY));
        window.draw(lineH);

        sf::RectangleShape lineV;
        float thicknessV = (i % 3 == 0) ? 3.0f : 1.0f;
        lineV.setSize(sf::Vector2f(thicknessV, GRID_SIZE * CELL_SIZE));
        lineV.setFillColor(sf::Color::White);
        float lineVX = GRID_OFFSET_X + i * CELL_SIZE - thicknessV / 2.0f;
        float lineVY = GRID_OFFSET_Y;
        lineV.setPosition(sf::Vector2f(lineVX, lineVY));
        window.draw(lineV);
    }

    if (fontLoaded) {
        sf::Text text(font);
        text.setCharacterSize(32);

        for (int r = 0; r < GRID_SIZE; ++r) {
            for (int c = 0; c < GRID_SIZE; ++c) {
                int value = grid[r][c].getValue();
                if (value == 0)
                    continue;

                text.setString(std::to_string(value));

                if (grid[r][c].isFixed()) {
                    text.setFillColor(sf::Color::White);
                } else {
                    // Valid moves: light blue, Invalid moves: red
                    if (grid[r][c].isValid()) {
                        text.setFillColor(sf::Color(100, 150, 255));
                    } else {
                        text.setFillColor(sf::Color(255, 50, 50));
                    }
                }

                float cellX = GRID_OFFSET_X + c * CELL_SIZE;
                float cellY = GRID_OFFSET_Y + r * CELL_SIZE;

                sf::FloatRect bounds = text.getLocalBounds();
                float textX = cellX + (CELL_SIZE - bounds.size.x) / 2.0f;
                float textY = cellY + (CELL_SIZE - bounds.size.y) / 2.0f - bounds.position.y;

                text.setPosition(sf::Vector2f(textX, textY));
                window.draw(text);
            }
        }
    }
}