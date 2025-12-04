#include "Window.h"

// Constructor: initialize the SFML RenderWindow object.
Window::Window(unsigned int width, unsigned int height, const std::string& title)
    : window(sf::VideoMode({width, height}), title)
{
    // You could also set a frame rate limit here if you want:
    // window.setFramerateLimit(60);
}

// Main loop: runs until the user closes the window.
void Window::run() {
    // The loop to keep the program running while the window is open.
    while (window.isOpen()) {
        processEvents();  // handle input and window events
        render();         // draw the current frame
    }
}

// Process all pending events using SFML 3's optional<Event> API.
void Window::processEvents() {
    // Keep polling events until there are none left this frame.
    while (const std::optional<sf::Event> event = window.pollEvent()) {
        if (!event)
            continue; // Safety check; pollEvent guarantees value in this loop.

        // Handle a "close window" event (click the X or system request).
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        // Handle mouse button presses.
        if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            // Only respond to left mouse button for now.
            if (mouseButtonPressed->button == sf::Mouse::Button::Left) {
                int mouseX = mouseButtonPressed->position.x;
                int mouseY = mouseButtonPressed->position.y;

                // Delegate the click to our SudokuGame instance.
                game.handleClick(mouseX, mouseY);
            }
        }

        // Handle keyboard input for entering numbers.
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            // Delegate keyboard input to our SudokuGame instance.
            game.handleNumberInput(keyPressed->code);
        }
    }
}

// Draw the current frame.
void Window::render() {
    // Clear the window with a background color (black).
    window.clear(sf::Color::Black);

    // Ask the game to draw its board and highlight.
    game.render(window);

    // Swap the buffers and show everything that was drawn.
    window.display();
}