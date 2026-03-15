/*
 * restrictedPiece.cpp
 * ChessProject (Improved)
 */
#include "player.h"
#include "restrictedPiece.h"

RestrictedPiece::RestrictedPiece(bool isWhite) : Piece(isWhite), _moved(false) {}
RestrictedPiece::~RestrictedPiece() {}

bool RestrictedPiece::moveTo(Player& byPlayer, Square& to)
{
    bool wasAlreadyMoved = _moved;
    bool valid = Piece::moveTo(byPlayer, to);

    if (valid && !wasAlreadyMoved)
        _moved = true;

    return valid;
}

bool RestrictedPiece::hasMoved() const { return _moved; }
void RestrictedPiece::setMoved(bool moved) { _moved = moved; }