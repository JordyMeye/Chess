/*
 * player.cpp
 * ChessProject (Improved)
 *
 * Key fixes vs original:
 *  - makeMove() input loop now properly clears cin on bad input (fixes
 *    the commented-out getline that left the stream in a bad state).
 *  - hasAnyLegalMove() added for checkmate/stalemate detection.
 *  - addPiece() added so promoted pieces are registered correctly.
 *  - printScore() shows captured material and total score.
 */
#include <iostream>
#include <limits>
#include "player.h"
#include "board.h"
#include "game.h"

using namespace std;

#define X_MIN 'a'
#define X_MAX 'h'
#define Y_MIN '1'
#define Y_MAX '8'

// ── Construction / destruction ────────────────────────────────────────────────

Player::Player(string name, bool isWhite, King& myKing, set<Piece*>& myPieces)
    : _name(name), _isWhite(isWhite), _myPieces(myPieces), _myKing(myKing)
{
}

Player::~Player() {}

// ── Input and move execution ──────────────────────────────────────────────────

bool Player::makeMove()
{
    // Announce check if applicable
    if (inCheck())
        cout << _name << " is in check!\n";

    auto validChar = [](char c, char lo, char hi) {
        return tolower(c) >= lo && tolower(c) <= hi;
        };

    auto readMove = [&](string& from, string& to) {
        cout << _name << " enter move (e.g. a2 a4), or 'score': ";
        cin >> from;

        if (from == "score") {
            printScore();
            Game::opponentOf(*this)->printScore();
            cin >> from;
        }

        cin >> to;
        };

    string fromStr, toStr;
    readMove(fromStr, toStr);

    // Validate algebraic notation and that the source square is occupied
    auto isValidSquare = [&](const string& s) {
        return s.length() == 2 &&
            validChar(s[0], X_MIN, X_MAX) &&
            validChar(s[1], Y_MIN, Y_MAX);
        };

    while (!isValidSquare(fromStr) || !isValidSquare(toStr) ||
        !Board::getBoard()->squareAt(tolower(fromStr[0]) - X_MIN,
            tolower(fromStr[1]) - Y_MIN)->occupied())
    {
        // Clear any bad state in cin
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cerr << "Invalid input. Use format 'a2 a4' (file + rank).\n";
        readMove(fromStr, toStr);
    }

    int fromX = tolower(fromStr[0]) - X_MIN;
    int fromY = tolower(fromStr[1]) - Y_MIN;
    int toX = tolower(toStr[0]) - X_MIN;
    int toY = tolower(toStr[1]) - Y_MIN;

    return Board::getBoard()
        ->squareAt(fromX, fromY)
        ->occupiedBy()
        ->moveTo(*this, *Board::getBoard()->squareAt(toX, toY));
}

// ── Check detection ───────────────────────────────────────────────────────────

bool Player::inCheck()
{
    Player* opp = Game::opponentOf(*this);

    for (set<Piece*>::iterator it = opp->myPieces()->begin();
        it != opp->myPieces()->end(); ++it)
    {
        Piece* p = *it;
        if (p->isOnSquare() && p->canMoveTo(*_myKing.location()))
            return true;
    }
    return false;
}

// ── Legal move scan (checkmate / stalemate detection) ─────────────────────────

bool Player::hasAnyLegalMove()
{
    Board* b = Board::getBoard();

    for (set<Piece*>::iterator it = _myPieces.begin();
        it != _myPieces.end(); ++it)
    {
        Piece* piece = *it;
        if (!piece->isOnSquare()) continue;

        // Try every square on the board
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
            {
                Square* dest = b->squareAt(x, y);
                if (dest == piece->location()) continue;

                // Quick geometry filter before the full moveTo simulation
                if (!piece->canMoveTo(*dest)) continue;

                // Don't capture own pieces
                if (dest->occupied() && dest->occupiedBy()->isWhite() == _isWhite)
                    continue;

                // Simulate the move to see if it leaves the king in check
                Piece* captured = dest->occupiedBy();
                Square* origSq = piece->location();

                if (captured) captured->setLocation(NULL);
                origSq->setOccupier(NULL);
                piece->setLocation(dest);
                dest->setOccupier(piece);

                bool leavesInCheck = inCheck();

                // Undo
                dest->setOccupier(captured);
                piece->setLocation(origSq);
                origSq->setOccupier(piece);
                if (captured) captured->setLocation(dest);

                if (!leavesInCheck) return true;
            }
        }
    }
    return false;
}

// ── Piece management ──────────────────────────────────────────────────────────

void Player::capture(Piece* aPiece)
{
    aPiece->setLocation(NULL);
    _capturedPieces.insert(aPiece);
}

void Player::addPiece(Piece* aPiece)
{
    _myPieces.insert(aPiece);
}

// ── Score display ─────────────────────────────────────────────────────────────

void Player::printScore() const
{
    cout << "\n--- " << _name << " | Score: " << score() << " ---\n";
    if (_capturedPieces.empty())
    {
        cout << "  No captures yet.\n";
    }
    else
    {
        cout << "  Captured: ";
        for (set<Piece*>::iterator it = _capturedPieces.begin();
            it != _capturedPieces.end(); ++it)
        {
            (*it)->display();
            cout << " ";
        }
        cout << "\n";
    }
}

// ── Getters ───────────────────────────────────────────────────────────────────

string Player::getName()  const { return _name; }
bool   Player::isWhite()  const { return _isWhite; }

int Player::score() const
{
    int total = 0;
    for (set<Piece*>::iterator it = _capturedPieces.begin();
        it != _capturedPieces.end(); ++it)
        total += (*it)->value();
    return total;
}

set<Piece*>* Player::myPieces() const { return &_myPieces; }
King* Player::myKing()   const { return &_myKing; }