/*
 * board.h
 * ChessProject (Improved)
 *
 * Singleton 8×8 board. Provides path-clearance queries and display.
 */
#ifndef BOARD_H
#define BOARD_H

#include <ostream>
#include "square.h"

using namespace std;

class Board
{
public:
    ~Board();

    /** Returns (or creates) the singleton Board instance. */
    static Board* getBoard();

    /**
     * Returns the square at (x, y).
     * Precondition: 0 <= x,y < 8. Bounds-checked with assert in debug builds.
     */
    Square* squareAt(int x, int y) const;

    /** True if (x,y) is within the 8×8 grid. */
    static bool inBounds(int x, int y);

    /** True iff every square strictly between from and to on the same file is empty. */
    bool isClearVertical(Square& from, Square& to) const;

    /** True iff every square strictly between from and to on the same rank is empty. */
    bool isClearHorizontal(Square& from, Square& to) const;

    /** True iff the move is diagonal AND every square strictly between from and to is empty. */
    bool isClearDiagonal(Square& from, Square& to) const;

    /** True if the square is on rank 1 or rank 8 (promotion row). */
    bool isEndRow(Square& location) const;

    /** Print the board to outStream with algebraic co-ordinates. */
    void display(ostream& outStream) const;

private:
    Board();

    static Board* _theBoard;
    static const int   _DIMENSION = 8;
    Square* _squares[_DIMENSION][_DIMENSION];
};

#endif // BOARD_H