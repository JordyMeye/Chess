/*
 * game.cpp
 * ChessProject (Improved)
 *
 * Key fixes vs original:
 *  - initialize() no longer leaks a heap-allocated set<Piece*>.
 *  - ~Game() / reset() no longer calls `delete &player1` on a static pointer
 *    (that was undefined behaviour and would crash).
 *  - isCheckmate() and isStalemate() implemented using Player::hasAnyLegalMove().
 *  - opponentOf() uses pointer comparison instead of name string comparison
 *    (safer and faster).
 */
#include "game.h"
#include "queen.h"
#include "bishop.h"
#include "knight.h"
#include "rook.h"
#include "pawn.h"
#include "king.h"
#include "square.h"

 // ── Static member definitions ─────────────────────────────────────────────────

Player* Game::player1 = NULL;
Player* Game::player2 = NULL;
Player* Game::nextPlayer = NULL;
set<Piece*> Game::whitePieces;
set<Piece*> Game::blackPieces;

// ── Construction / destruction ────────────────────────────────────────────────

Game::Game() {}
Game::~Game() {}

// ── Initialisation ────────────────────────────────────────────────────────────

/** Helper: create a piece, place it on the board, add it to the set. */
static void place(Piece* p, int x, int y, set<Piece*>& pieces)
{
    Square* sq = Board::getBoard()->squareAt(x, y);
    sq->setOccupier(p);
    p->setLocation(sq);
    pieces.insert(p);
}

void Game::initialize()
{
    // Clear any previous state
    whitePieces.clear();
    blackPieces.clear();

    // ── White pieces ──────────────────────────────────────────────────────────
    place(new Rook(true), 0, 0, whitePieces);
    place(new Knight(true), 1, 0, whitePieces);
    place(new Bishop(true), 2, 0, whitePieces);
    place(new Queen(true), 3, 0, whitePieces);
    place(new Bishop(true), 5, 0, whitePieces);
    place(new Knight(true), 6, 0, whitePieces);
    place(new Rook(true), 7, 0, whitePieces);
    for (int i = 0; i < 8; i++)
        place(new Pawn(true), i, 1, whitePieces);

    King* whiteKing = new King(true);
    place(whiteKing, 4, 0, whitePieces);
    player1 = new Player("White", true, *whiteKing, whitePieces);

    // ── Black pieces ──────────────────────────────────────────────────────────
    place(new Rook(false), 0, 7, blackPieces);
    place(new Knight(false), 1, 7, blackPieces);
    place(new Bishop(false), 2, 7, blackPieces);
    place(new Queen(false), 3, 7, blackPieces);
    place(new Bishop(false), 5, 7, blackPieces);
    place(new Knight(false), 6, 7, blackPieces);
    place(new Rook(false), 7, 7, blackPieces);
    for (int i = 0; i < 8; i++)
        place(new Pawn(false), i, 6, blackPieces);

    King* blackKing = new King(false);
    place(blackKing, 4, 7, blackPieces);
    player2 = new Player("Black", false, *blackKing, blackPieces);

    // White moves first; getNextPlayer() will flip to player1 on the first call
    nextPlayer = player2;

    // Reset en passant window
    Pawn::enPassantTarget = NULL;
}

// ── Turn management ───────────────────────────────────────────────────────────

Player* Game::getNextPlayer()
{
    nextPlayer = opponentOf(*nextPlayer);
    return nextPlayer;
}

Player* Game::opponentOf(Player& player)
{
    // Use pointer identity – safer than name string comparison
    return (&player == player1) ? player2 : player1;
}

// ── Game-over conditions ──────────────────────────────────────────────────────

bool Game::isCheckmate(Player& player)
{
    return player.inCheck() && !player.hasAnyLegalMove();
}

bool Game::isStalemate(Player& player)
{
    return !player.inCheck() && !player.hasAnyLegalMove();
}

// ── Cleanup ───────────────────────────────────────────────────────────────────

void Game::reset()
{
    // Delete all pieces
    for (set<Piece*>::iterator it = whitePieces.begin(); it != whitePieces.end(); ++it)
        delete* it;
    whitePieces.clear();

    for (set<Piece*>::iterator it = blackPieces.begin(); it != blackPieces.end(); ++it)
        delete* it;
    blackPieces.clear();

    // Delete players (they are heap-allocated in initialize())
    delete player1; player1 = NULL;
    delete player2; player2 = NULL;
    nextPlayer = NULL;

    Pawn::enPassantTarget = NULL;
}