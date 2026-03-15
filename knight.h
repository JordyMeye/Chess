/*
 * knight.h
 * ChessProject (Improved)
 */
#ifndef KNIGHT_H
#define KNIGHT_H

#include "piece.h"

class Knight : public Piece
{
public:
    Knight(bool isWhite);
    ~Knight();

    int  value()                     const;
    char getSymbol()                 const;
    bool canMoveTo(Square& location) const;
};

#endif // KNIGHT_H