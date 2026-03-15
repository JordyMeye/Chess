/*
 * pawn.cpp
 * ChessProject (Improved)
 *
 * En passant rules:
 *   - When a pawn makes a double-step advance, it is recorded in
 *     Pawn::enPassantTarget.
 *   - On the very next half-move, an adjacent opponent pawn may capture it
 *     diagonally onto the empty square it passed through.
 *   - After any other move the en passant window is closed (target reset to NULL).
 *
 * Promotion:
 *   - When a pawn reaches the back rank the player is prompted to pick
 *     Q (queen), R (rook), B (bishop) or N (knight).
 *   - The new piece is created, handed to the player, and used as a delegate
 *     for all subsequent movement.
 */
#include <iostream>
#include <limits>
#include "pawn.h"
#include "queen.h"
#include "rook.h"
#include "bishop.h"
#include "knight.h"
#include "board.h"
#include "player.h"
using namespace std;

Pawn* Pawn::enPassantTarget = NULL;

// ── Construction / destruction ────────────────────────────────────────────────

Pawn::Pawn(bool isWhite) : RestrictedPiece(isWhite), _delegate(NULL) {}

Pawn::~Pawn()
{
    // The delegate is owned by the player's piece set after promotion,
    // so we do NOT delete it here.
}

// ── Accessors ─────────────────────────────────────────────────────────────────

void Pawn::setLocation(Square* location)
{
    Piece::setLocation(location);
}

int  Pawn::value()     const { return 1; }
char Pawn::getSymbol() const { return 'P'; }

// ── Display ───────────────────────────────────────────────────────────────────

void Pawn::display() const
{
    if (_delegate)
        _delegate->display();
    else
        cout << _color << 'P';
}

// ── Geometry check ────────────────────────────────────────────────────────────

bool Pawn::canMoveTo(Square& dest) const
{
    if (this->location() == &dest) return false;

    if (_delegate)
        return _delegate->canMoveTo(dest);

    int dx = dest.getX() - this->location()->getX();
    int dy = dest.getY() - this->location()->getY();

    // Black moves in the negative-y direction; normalise so "forward" = +dy
    if (!isWhite()) { dx = -dx; dy = -dy; }

    // 1. One square forward to an empty square
    if (dy == 1 && dx == 0 && !dest.occupied())
        return true;

    // 2. Two squares forward from starting rank (clear vertical)
    if (dy == 2 && dx == 0 && !hasMoved() && !dest.occupied() &&
        Board::getBoard()->isClearVertical(*this->location(), dest))
        return true;

    // 3. Diagonal capture of an enemy piece
    if (dy == 1 && abs(dx) == 1 && dest.occupied())
        return true;

    // 4. En passant capture (destination is empty, but an adjacent pawn is the target)
    if (dy == 1 && abs(dx) == 1 && !dest.occupied() &&
        enPassantTarget != NULL)
    {
        // The en passant target pawn sits on the same rank as us, adjacent file
        Square* targetSq = enPassantTarget->location();
        if (targetSq &&
            targetSq->getX() == dest.getX() &&
            targetSq->getY() == this->location()->getY() &&
            enPassantTarget->isWhite() != isWhite())
            return true;
    }

    return false;
}

// ── Promotion helper ──────────────────────────────────────────────────────────

Piece* Pawn::promote(Player& byPlayer)
{
    char choice = 0;
    cout << "\nPawn promotion! Choose piece for " << byPlayer.getName() << ":\n"
        << "  Q = Queen   R = Rook   B = Bishop   N = Knight\n"
        << "Choice: ";

    while (true)
    {
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = toupper(choice);
        if (choice == 'Q' || choice == 'R' || choice == 'B' || choice == 'N')
            break;
        cout << "Invalid choice. Enter Q, R, B or N: ";
    }

    Piece* newPiece = NULL;
    switch (choice)
    {
    case 'Q': newPiece = new Queen(isWhite()); break;
    case 'R': newPiece = new Rook(isWhite()); break;
    case 'B': newPiece = new Bishop(isWhite()); break;
    case 'N': newPiece = new Knight(isWhite()); break;
    }

    newPiece->setLocation(this->location());
    byPlayer.addPiece(newPiece);   // register with player so check-detection sees it
    return newPiece;
}

// ── moveTo override ───────────────────────────────────────────────────────────

bool Pawn::moveTo(Player& byPlayer, Square& to)
{
    bool valid = false;

    if (_delegate)
    {
        // Promoted pawn: use delegate for geometry, but move this object's square.
        if (!_delegate->canMoveTo(to)) return false;

        // Check for captures
        Piece* toCapture = to.occupiedBy();
        if (toCapture && toCapture->isWhite() == isWhite()) return false;

        Square* from = this->location();
        if (toCapture) toCapture->setLocation(NULL);
        from->setOccupier(NULL);
        setLocation(&to);
        to.setOccupier(this);

        if (byPlayer.inCheck())
        {
            // Undo
            setLocation(from);
            from->setOccupier(this);
            to.setOccupier(toCapture);
            if (toCapture) toCapture->setLocation(&to);
            return false;
        }
        if (toCapture) byPlayer.capture(toCapture);

        // Sync delegate location
        _delegate->setLocation(&to);
        enPassantTarget = NULL;
        return true;
    }

    // ── En passant capture ────────────────────────────────────────────────────
    int dx = to.getX() - this->location()->getX();
    int dy = to.getY() - this->location()->getY();
    if (!isWhite()) { dx = -dx; dy = -dy; }

    bool isEnPassant = (dy == 1 && abs(dx) == 1 && !to.occupied() &&
        enPassantTarget != NULL &&
        enPassantTarget->location() != NULL &&
        enPassantTarget->location()->getX() == to.getX() &&
        enPassantTarget->location()->getY() == this->location()->getY() &&
        enPassantTarget->isWhite() != isWhite());

    if (isEnPassant)
    {
        Square* capturedSq = enPassantTarget->location();
        Piece* captured = enPassantTarget;

        // Temporarily remove the captured pawn
        capturedSq->setOccupier(NULL);
        captured->setLocation(NULL);

        // Move this pawn
        Square* from = this->location();
        from->setOccupier(NULL);
        setLocation(&to);
        to.setOccupier(this);

        if (byPlayer.inCheck())
        {
            // Undo everything
            setLocation(from);
            from->setOccupier(this);
            to.setOccupier(NULL);
            captured->setLocation(capturedSq);
            capturedSq->setOccupier(captured);
            return false;
        }

        byPlayer.capture(captured);
        cout << byPlayer.getName() << " captures en passant!\n";
        enPassantTarget = NULL;
        setMoved(true);
        return true;
    }

    // ── Normal pawn move ──────────────────────────────────────────────────────
    bool wasDoubleStep = (!hasMoved() &&
        abs(to.getY() - this->location()->getY()) == 2);

    valid = RestrictedPiece::moveTo(byPlayer, to);

    if (valid)
    {
        // Update en passant window
        enPassantTarget = wasDoubleStep ? this : NULL;

        // Check for promotion
        if (Board::getBoard()->isEndRow(*this->location()))
        {
            _delegate = promote(byPlayer);
            cout << byPlayer.getName() << " promotes pawn to "
                << _delegate->getSymbol() << "!\n";
        }
    }
    else
    {
        enPassantTarget = NULL;
    }

    return valid;
}