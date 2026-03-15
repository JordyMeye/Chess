/*
 * game.h
 * ChessProject (Improved)
 *
 * Improvements vs original:
 *  - Added isCheckmate() and isStalemate() for proper game-over detection.
 *  - Fixed destructor (no longer calls delete on static Player pointers).
 *  - Added reset() to clean up state for a potential new game.
 */
#ifndef GAME_H
#define GAME_H

#include <set>
#include <iostream>
#include "board.h"
#include "piece.h"
#include "player.h"
using namespace std;

class Game
{
public:
    ~Game();

    /** Initialise a fresh game: place all pieces, create both players. */
    static void initialize();

    /** Advance the turn and return the player who should move next. */
    static Player* getNextPlayer();

    /** Return the opponent of the given player. */
    static Player* opponentOf(Player& player);

    /**
     * True if the given player is in check AND has no legal move.
     * The game is over; the opponent wins.
     */
    static bool isCheckmate(Player& player);

    /**
     * True if the given player is NOT in check but has no legal move.
     * The game ends in a draw.
     */
    static bool isStalemate(Player& player);

    /** Free all dynamic memory and reset static state. */
    static void reset();

private:
    Game();

    static Player*      player1;
    static Player*      player2;
    static Player*      nextPlayer;
    static set<Piece*>  whitePieces;
    static set<Piece*>  blackPieces;
};

#endif // GAME_H