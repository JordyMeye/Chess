/*
 * pawn.h
 * ChessProject (Improved)
 *
 * Improvements vs original:
 *  - Implements getSymbol() – fixes the abstract-class compile error.
 *  - En passant capture supported.
 *  - Pawn promotion lets the player choose piece (Q / R / B / N).
 *  - Promotion delegate properly added to the player's piece set.
 */
#ifndef PAWN_H
#define PAWN_H

#include <iostream>
#include "restrictedPiece.h"
using namespace std;

class Pawn : public RestrictedPiece
{
public:
    Pawn(bool isWhite);
    ~Pawn();

    void setLocation(Square* location);

    int  value()                     const;
    char getSymbol()                 const;   // returns 'P'
    bool canMoveTo(Square& location) const;

    /**
     * Overrides moveTo to handle:
     *  - en passant capture
     *  - pawn promotion with player choice
     */
    bool moveTo(Player& byPlayer, Square& to);

    void display() const;

    /**
     * Records the square the pawn just double-stepped to (used for
     * en passant detection by the opponent on the very next move).
     * NULL if the pawn did not just double-step.
     */
    static Pawn* enPassantTarget;   // the pawn that can be captured en passant

private:
    /** Ask the player which piece to promote to; returns the new piece. */
    Piece* promote(Player& byPlayer);

    Piece* _delegate;   // non-NULL after promotion
};

#endif // PAWN_H