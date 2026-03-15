/*
 * piece.h
 * ChessProject (Improved)
 *
 * Abstract base for every chess piece.
 * Improvements vs original:
 *  - Added getSymbol() pure virtual for consistent single-char identification.
 *  - display() now has a default implementation using getSymbol().
 *  - Cleaner const correctness throughout.
 */
#ifndef PIECE_H
#define PIECE_H

#include <string>
#include <ostream>
#include "square.h"
#include "board.h"

class Player;
using namespace std;

class Piece
{
public:
    Piece(bool isWhite);
    virtual ~Piece();

    /**
     * Attempt to move this piece to toSquare on behalf of byPlayer.
     * Validates ownership, geometry, captures and checks.
     * Returns true iff the move was legal and was executed.
     */
    virtual bool moveTo(Player& byPlayer, Square& toSquare);

    /** Update the piece's tracked square (NULL = off board). */
    virtual void setLocation(Square* location);

    /** Material value of the piece (used for scoring). */
    virtual int value() const = 0;

    /** Single uppercase letter identifying the piece type (P N B R Q K). */
    virtual char getSymbol() const = 0;

    /**
     * Geometry-only move legality check (no color/check validation here).
     * Must be overridden by every concrete piece.
     */
    virtual bool canMoveTo(Square& location) const = 0;

    /** Print the two-character piece code (color + symbol) to cout. */
    virtual void display() const;

    bool    isWhite()    const;
    string  color()      const;    // "W" or "B"
    bool    isOnSquare() const;
    Square* location()   const;

protected:
    bool   _isWhite;
    string _color;    // "W" or "B"

private:
    Square* _square;
};

#endif // PIECE_H