#ifndef WINDOW_H
#define WINDOW_H

#include <SFML/Graphics.hpp>   // For sf::RenderWindow, etc.
#include <string>              // For std::string
#include <optional>            // For std::optional (SFML 3 event system)
#include "Sudoku_Game.h"        // Our SudokuGame class

// Window class:
// - Wraps an sf::RenderWindow
// - Owns a SudokuGame instance
// - Handles the main loop (run())
// - Translates SFML events into game actions.
class Window {
public:
    // Construct the window with a given width, height, and title.
    Window(unsigned int width, unsigned int height, const std::string& title);

    // Run the main loop: process events, update, render.
    void run();

private:
    // The SFML window where everything is displayed.
    sf::RenderWindow window;

    // Our game logic and board.
    SudokuGame game;

    // Handle incoming SFML events.
    void processEvents();

    // Draw one frame to the window.
    void render();
};

#endif // WINDOW_H
