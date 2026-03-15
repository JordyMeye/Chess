/*
 * piece.cpp
 * ChessProject (Improved)
 */
#include <iostream>
#include <string>
#include "piece.h"
#include "player.h"

using namespace std;

Piece::Piece(bool isWhite) : _isWhite(isWhite), _square(NULL)
{
    _color = isWhite ? "W" : "B";
}

Piece::~Piece() {}

// ── Default display ───────────────────────────────────────────────────────────

void Piece::display() const
{
    cout << _color << getSymbol();
}

// ── Core movement logic ───────────────────────────────────────────────────────

bool Piece::moveTo(Player& byPlayer, Square& toSquare)
{
    // 1. The piece must belong to the moving player.
    if (_isWhite != byPlayer.isWhite()) return false;

    // 2. Geometry check.
    if (!canMoveTo(toSquare)) return false;

    // 3. Capture check: target square occupied by same color → illegal.
    Piece* toCapture = toSquare.occupiedBy();
    if (toCapture && toCapture->isWhite() == _isWhite) return false;

    // 4. Tentatively make the move.
    Square* fromSquare = _square;

    if (toCapture) toCapture->setLocation(NULL);    // temporarily off board
    _square->setOccupier(NULL);
    _square = &toSquare;
    _square->setOccupier(this);

    // 5. Verify the move does not leave our own king in check.
    if (byPlayer.inCheck())
    {
        // Undo the move.
        _square = fromSquare;
        _square->setOccupier(this);
        toSquare.setOccupier(toCapture);
        if (toCapture) toCapture->setLocation(&toSquare);
        return false;
    }

    // 6. Move is legal – commit the capture.
    if (toCapture)
        byPlayer.capture(toCapture);

    return true;
}

// ── Location accessors ────────────────────────────────────────────────────────

void Piece::setLocation(Square* location) { _square = location; }
bool    Piece::isWhite()    const { return _isWhite; }
string  Piece::color()      const { return _color; }
bool    Piece::isOnSquare() const { return _square != NULL; }
Square* Piece::location()   const { return _square; }