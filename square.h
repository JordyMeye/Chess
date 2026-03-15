/*
 * square.h
 * ChessProject (Improved)
 *
 * Represents a single square on the chess board.
 */
#ifndef SQUARE_H
#define SQUARE_H

class Piece;

class Square
{
public:
    Square(int x, int y);
    Square();
    ~Square();

    /** Set the piece occupying this square (NULL to clear). */
    void setOccupier(Piece* piece);

    /** Column index 0-7 (a-h). */
    int getX() const;

    /** Row index 0-7 (1-8). */
    int getY() const;

    /** Returns true if a piece is on this square. */
    bool occupied() const;

    /** Returns the piece on this square, or NULL. */
    Piece* occupiedBy() const;

private:
    int    _x;
    int    _y;
    Piece* _piece;
};

#endif // SQUARE_H