/*
 * queen.cpp
 * ChessProject (Improved)
 */
#include "queen.h"

Queen::Queen(bool isWhite) : Piece(isWhite) {}
Queen::~Queen() {}

int  Queen::value()     const { return 9; }
char Queen::getSymbol() const { return 'Q'; }

bool Queen::canMoveTo(Square& location) const
{
    if (this->location() == &location) return false;

    Board* b = Board::getBoard();
    return b->isClearVertical(*this->location(), location) ||
        b->isClearHorizontal(*this->location(), location) ||
        b->isClearDiagonal(*this->location(), location);
}