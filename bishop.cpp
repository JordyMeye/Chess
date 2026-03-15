/*
 * bishop.cpp
 * ChessProject (Improved)
 */
#include "bishop.h"

Bishop::Bishop(bool isWhite) : Piece(isWhite) {}
Bishop::~Bishop() {}

int  Bishop::value()     const { return 3; }
char Bishop::getSymbol() const { return 'B'; }

bool Bishop::canMoveTo(Square& location) const
{
    // Same square is not a valid move
    if (this->location() == &location) return false;

    return Board::getBoard()->isClearDiagonal(*this->location(), location);
}