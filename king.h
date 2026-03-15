/*
 * king.h
 * ChessProject (Improved)
 *
 * Improvements vs original:
 *  - Implements getSymbol() to fix the abstract-class compile error.
 *  - Adds castling support (kingside and queenside).
 *  - canMoveTo() still handles normal 1-square moves.
 *  - moveTo() override handles the castling rook move atomically.
 */
#ifndef KING_H
#define KING_H

#include <iostream>
#include "restrictedPiece.h"
using namespace std;

class King : public RestrictedPiece
{
public:
    King(bool isWhite);
    ~King();

    int  value()                          const;
    char getSymbol()                      const;   // returns 'K'
    bool canMoveTo(Square& location)      const;

    /**
     * Overrides Piece::moveTo to handle castling:
     * if the king moves 2 squares horizontally and castling conditions
     * are met, the rook is also moved atomically.
     */
    bool moveTo(Player& byPlayer, Square& to);

private:
    /**
     * Returns true if castling towards the given rook square is legal:
     *   - neither king nor rook has moved
     *   - squares between them are clear
     *   - king does not start in, pass through, or land in check
     */
    bool canCastle(Player& byPlayer, int rookX) const;
};

#endif // KING_H