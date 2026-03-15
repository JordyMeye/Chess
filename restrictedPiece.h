/*
 * restrictedPiece.h
 * ChessProject (Improved)
 *
 * A Piece that additionally tracks whether it has ever moved.
 * Used by Pawn, King and Rook (castling / two-square pawn advance).
 */
#ifndef RESTRICTED_H
#define RESTRICTED_H

#include "piece.h"

class Player;

class RestrictedPiece : public Piece
{
public:
    RestrictedPiece(bool isWhite);
    virtual ~RestrictedPiece();

    /**
     * Delegates to Piece::moveTo(), then sets _moved = true on the first
     * successful move.
     */
    virtual bool moveTo(Player& byPlayer, Square& to);

    /** True if the piece has been moved at least once. */
    bool hasMoved() const;

    /**
     * Allows the game to forcibly reset the moved flag (used when undoing
     * a move during check-detection simulation).
     */
    void setMoved(bool moved);

private:
    bool _moved;
};

#endif // RESTRICTED_H