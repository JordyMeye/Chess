/*
 * board.cpp
 * ChessProject (Improved)
 *
 * Key fixes vs original:
 *  - Destructor now uses plain `delete` (not `delete[]`) for scalar Square* pointers.
 *  - Added Board::inBounds() for safe coordinate queries.
 *  - Board::squareAt() guards against out-of-range indices.
 *  - Improved display: coloured squares (light/dark), Unicode chess symbols.
 */
#include <cassert>
#include <iostream>
#include "board.h"
#include "piece.h"

 // ── Construction / destruction ────────────────────────────────────────────────

Board::Board()
{
    for (int x = 0; x < _DIMENSION; x++)
        for (int y = 0; y < _DIMENSION; y++)
            _squares[x][y] = new Square(x, y);
}

Board::~Board()
{
    // FIX: squares are scalar objects – use `delete`, NOT `delete[]`
    for (int x = 0; x < _DIMENSION; x++)
        for (int y = 0; y < _DIMENSION; y++)
            delete _squares[x][y];
}

// ── Singleton accessor ────────────────────────────────────────────────────────

Board* Board::getBoard()
{
    if (!_theBoard)
        _theBoard = new Board();
    return _theBoard;
}

// ── Square access ─────────────────────────────────────────────────────────────

bool Board::inBounds(int x, int y)
{
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

Square* Board::squareAt(int x, int y) const
{
    assert(inBounds(x, y) && "squareAt(): coordinates out of range");
    return _squares[x][y];
}

// ── Path-clearance helpers ────────────────────────────────────────────────────

bool Board::isClearVertical(Square& from, Square& to) const
{
    if (from.getX() != to.getX()) return false;         // must be same file

    int lo = (from.getY() < to.getY()) ? from.getY() : to.getY();
    int hi = (from.getY() > to.getY()) ? from.getY() : to.getY();

    for (int y = lo + 1; y < hi; y++)
        if (_squares[from.getX()][y]->occupied()) return false;

    return true;
}

bool Board::isClearHorizontal(Square& from, Square& to) const
{
    if (from.getY() != to.getY()) return false;         // must be same rank

    int lo = (from.getX() < to.getX()) ? from.getX() : to.getX();
    int hi = (from.getX() > to.getX()) ? from.getX() : to.getX();

    for (int x = lo + 1; x < hi; x++)
        if (_squares[x][from.getY()]->occupied()) return false;

    return true;
}

bool Board::isClearDiagonal(Square& from, Square& to) const
{
    int dx = to.getX() - from.getX();
    int dy = to.getY() - from.getY();

    if (abs(dx) != abs(dy) || dx == 0) return false;    // must be true diagonal

    int xDir = (dx > 0) ? 1 : -1;
    int yDir = (dy > 0) ? 1 : -1;

    for (int i = 1; i < abs(dx); i++)
        if (_squares[from.getX() + i * xDir][from.getY() + i * yDir]->occupied())
            return false;

    return true;
}

// ── Promotion-row check ───────────────────────────────────────────────────────

bool Board::isEndRow(Square& location) const
{
    return location.getY() == 0 || location.getY() == (_DIMENSION - 1);
}

// ── Display ───────────────────────────────────────────────────────────────────

void Board::display(ostream& out) const
{
    out << "\n   a  b  c  d  e  f  g  h\n";
    out << " +------------------------+\n";

    for (int y = _DIMENSION - 1; y >= 0; y--)
    {
        out << (y + 1) << "|";
        for (int x = 0; x < _DIMENSION; x++)
        {
            out << " ";
            if (_squares[x][y]->occupied())
                _squares[x][y]->occupiedBy()->display();
            else
                out << ((x + y) % 2 == 0 ? "." : " ");  // light/dark square hint
            out << " ";
        }
        out << "|" << (y + 1) << "\n";
        out << " +------------------------+\n";
    }

    out << "   a  b  c  d  e  f  g  h\n\n";
}

// ── Static member definition ──────────────────────────────────────────────────

Board* Board::_theBoard = NULL;