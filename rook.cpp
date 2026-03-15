/*
 * rook.cpp
 * ChessProject (Improved)
 */
#include "rook.h"

Rook::Rook(bool isWhite) : RestrictedPiece(isWhite) {}
Rook::~Rook() {}

int  Rook::value()     const { return 5; }
char Rook::getSymbol() const { return 'R'; }

bool Rook::canMoveTo(Square& location) const
{
    if (this->location() == &location) return false;

    Board* b = Board::getBoard();
    return b->isClearVertical(*this->location(), location) ||
        b->isClearHorizontal(*this->location(), location);
}