/*
 * queen.h
 * ChessProject (Improved)
 */
#ifndef QUEEN_H
#define QUEEN_H

#include "piece.h"

class Queen : public Piece
{
public:
    Queen(bool isWhite);
    ~Queen();

    int  value()                     const;
    char getSymbol()                 const;
    bool canMoveTo(Square& location) const;
};

#endif // QUEEN_H