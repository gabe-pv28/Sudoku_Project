#include "Window.h"

// Entry point of the program.
int main() {
    // Create a Window object with:
    //  - width  = 800 pixels
    //  - height = 600 pixels
    //  - title  = "Sudoku Window Test"
    Window window(800, 600, "Sudoku Window Test");

    // Start the main loop. This will keep the window open until the user closes it.
    window.run();

    // Return 0 to indicate successful program termination.
    return 0;
}