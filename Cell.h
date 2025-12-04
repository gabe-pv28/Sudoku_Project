#ifndef CELL_H
#define CELL_H

// Cell represents a single square in the Sudoku grid.
// It only stores data (value + "fixed" flag) and provides
// small helper methods to access and modify that data.
//
// We keep this class completely independent of SFML so
// the "game logic" is separated from graphics.

class Cell {
public:
    // Constructor:
    //  - v: initial value (0 means "empty")
    //  - f: whether this cell is fixed (part of the original puzzle)
    //
    // We use default parameters so we can create a default Cell()
    // that has value = 0 and fixed = false.
    Cell(int v = 0, bool f = false)
        : value(v), fixed(f) {}

    // Returns the current value stored in this cell.
    // Valid values: 0–9 (with 0 meaning "no number yet").
    int getValue() const { return value; }

    // Returns true if this cell is part of the original puzzle
    // and should not be changed by the player.
    bool isFixed() const { return fixed; }

    // Sets the value of the cell.
    // IMPORTANT:
    //  - If the cell is "fixed", we ignore attempts to change it.
    void setValue(int v) {
        if (!fixed) {
            value = v;
        }
    }

    // Turns the fixed flag on or off.
    void setFixed(bool f) { fixed = f; }
    void setValid(bool v) { valid = v; }
    bool isValid() const { return valid; }

private:
    int  value;  // 0–9 (0 = empty)
    bool fixed;  // true = original puzzle, false = user-editable
    bool valid = true;
};

#endif // CELL_H
