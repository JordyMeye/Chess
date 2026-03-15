/*
 * knight.cpp
 * ChessProject (Improved)
 */
#include "knight.h"

Knight::Knight(bool isWhite) : Piece(isWhite) {}
Knight::~Knight() {}

int  Knight::value()     const { return 3; }
char Knight::getSymbol() const { return 'N'; }

bool Knight::canMoveTo(Square& location) const
{
    if (this->location() == &location) return false;

    int dx = abs(location.getX() - this->location()->getX());
    int dy = abs(location.getY() - this->location()->getY());

    // L-shape: (1,2) or (2,1)
    return (dx == 1 && dy == 2) || (dx == 2 && dy == 1);
}