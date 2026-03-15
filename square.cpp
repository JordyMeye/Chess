/*
 * square.cpp
 * ChessProject (Improved)
 */
#include "piece.h"
#include "square.h"

Square::Square(int x, int y) : _x(x), _y(y), _piece(NULL) {}
Square::Square() : _x(0), _y(0), _piece(NULL) {}
Square::~Square() {}

void Square::setOccupier(Piece* piece) { _piece = piece; }
int  Square::getX()     const { return _x; }
int  Square::getY()     const { return _y; }
bool Square::occupied() const { return _piece != NULL; }
Piece* Square::occupiedBy() const { return _piece; }