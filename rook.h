/*
 * rook.h
 * ChessProject (Improved)
 */
#ifndef ROOK_H
#define ROOK_H

#include "restrictedPiece.h"

class Rook : public RestrictedPiece
{
public:
    Rook(bool isWhite);
    ~Rook();

    int  value()                     const;
    char getSymbol()                 const;
    bool canMoveTo(Square& location) const;
};

#endif // ROOK_H