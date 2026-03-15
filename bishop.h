/*
 * bishop.h
 * ChessProject (Improved)
 */
#ifndef BISHOP_H
#define BISHOP_H

#include "piece.h"

class Bishop : public Piece
{
public:
    Bishop(bool isWhite);
    ~Bishop();

    int  value()                     const;
    char getSymbol()                 const;
    bool canMoveTo(Square& location) const;
};

#endif // BISHOP_H