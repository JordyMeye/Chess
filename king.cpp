/*
 * king.cpp
 * ChessProject (Improved)
 *
 * Castling rules implemented:
 *  - Kingside  (O-O):  King e1→g1, Rook h1→f1  (white)
 *                      King e8→g8, Rook h8→f8  (black)
 *  - Queenside (O-O-O): King e1→c1, Rook a1→d1 (white)
 *                       King e8→c8, Rook a8→d8 (black)
 *
 *  Conditions checked:
 *   1. King has not moved.
 *   2. Rook on that side has not moved.
 *   3. All squares between king and rook are empty.
 *   4. King is not currently in check.
 *   5. King does not pass through a square attacked by the opponent.
 *   6. King does not land on a square attacked by the opponent.
 */
#include <iostream>
#include "king.h"
#include "rook.h"
#include "player.h"
#include "board.h"
using namespace std;

King::King(bool isWhite) : RestrictedPiece(isWhite) {}
King::~King() {}

int  King::value()     const { return 0; }
char King::getSymbol() const { return 'K'; }

// ── Geometry check (normal king moves only) ───────────────────────────────────

bool King::canMoveTo(Square& location) const
{
    if (this->location() == &location) return false;

    int dx = abs(location.getX() - this->location()->getX());
    int dy = abs(location.getY() - this->location()->getY());

    // Normal king move: one square in any direction
    return dx <= 1 && dy <= 1 && (dx + dy > 0);
}

// ── Castling helper ───────────────────────────────────────────────────────────

bool King::canCastle(Player& byPlayer, int rookX) const
{
    int row = isWhite() ? 0 : 7;
    int kingX = 4; // King always starts on e-file

    // 1. King must not have moved
    if (hasMoved()) return false;

    // 2. Rook must exist, be on the correct square, and not have moved
    Square* rookSquare = Board::getBoard()->squareAt(rookX, row);
    if (!rookSquare->occupied()) return false;

    Piece* rookPiece = rookSquare->occupiedBy();
    Rook* rook = dynamic_cast<Rook*>(rookPiece);
    if (!rook || rook->isWhite() != isWhite()) return false;
    if (rook->hasMoved()) return false;

    // 3. All squares between king and rook must be empty
    int lo = (kingX < rookX) ? kingX : rookX;
    int hi = (kingX > rookX) ? kingX : rookX;
    for (int x = lo + 1; x < hi; x++)
        if (Board::getBoard()->squareAt(x, row)->occupied()) return false;

    // 4. King must not currently be in check
    if (byPlayer.inCheck()) return false;

    // 5 & 6. King must not pass through or land in check.
    //   King moves from e→f→g (kingside) or e→d→c (queenside).
    int direction = (rookX > kingX) ? 1 : -1;
    for (int step = 1; step <= 2; step++)
    {
        int testX = kingX + step * direction;

        // Temporarily move king to testX
        Square* from = this->location();
        Square* testSquare = Board::getBoard()->squareAt(testX, row);

        from->setOccupier(NULL);
        const_cast<King*>(this)->setLocation(testSquare);
        testSquare->setOccupier(const_cast<King*>(this));

        bool attacked = byPlayer.inCheck();

        // Undo
        testSquare->setOccupier(NULL);
        const_cast<King*>(this)->setLocation(from);
        from->setOccupier(const_cast<King*>(this));

        if (attacked) return false;
    }

    return true;
}

// ── moveTo override (handles castling) ───────────────────────────────────────

bool King::moveTo(Player& byPlayer, Square& to)
{
    int row = isWhite() ? 0 : 7;
    int dx = to.getX() - this->location()->getX();

    // Detect a castling attempt: king moves exactly 2 squares horizontally
    if (abs(dx) == 2 && to.getY() == row)
    {
        int rookX = (dx > 0) ? 7 : 0;   // kingside rook at x=7, queenside at x=0
        int rookDestX = (dx > 0) ? 5 : 3;   // rook lands on f or d file

        if (!canCastle(byPlayer, rookX)) return false;

        // Execute the castling move atomically
        Square* kingFrom = this->location();
        Square* rookFrom = Board::getBoard()->squareAt(rookX, row);
        Square* rookDest = Board::getBoard()->squareAt(rookDestX, row);
        Piece* rook = rookFrom->occupiedBy();

        // Move king
        kingFrom->setOccupier(NULL);
        setLocation(&to);
        to.setOccupier(this);
        setMoved(true);

        // Move rook
        rookFrom->setOccupier(NULL);
        rook->setLocation(rookDest);
        rookDest->setOccupier(rook);
        static_cast<RestrictedPiece*>(rook)->setMoved(true);

        cout << byPlayer.getName() << " castles "
            << (dx > 0 ? "kingside" : "queenside") << "!\n";
        return true;
    }

    // Normal king move – delegate to RestrictedPiece::moveTo
    return RestrictedPiece::moveTo(byPlayer, to);
}