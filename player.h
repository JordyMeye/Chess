/*
 * player.h
 * ChessProject (Improved)
 *
 * Improvements vs original:
 *  - hasAnyLegalMove(): used to detect checkmate vs stalemate.
 *  - addPiece(): lets pawn promotion register a new piece with the player
 *    so that check-detection sees the promoted piece correctly.
 *  - printScore(): displays captured pieces and material score.
 *  - Fixed input loop (getline properly clears the stream).
 */
#ifndef PLAYER_H
#define PLAYER_H

#include <set>
#include <string>
#include "piece.h"
#include "king.h"
using namespace std;

class Player
{
public:
    Player(string name, bool isWhite, King& myKing, set<Piece*>& myPieces);
    ~Player();

    /** Prompt for and execute one legal move. Returns true if successful. */
    bool makeMove();

    /** True if any of the opponent's pieces can capture our king right now. */
    bool inCheck();

    /**
     * True if at least one piece owned by this player has a legal move.
     * Used to distinguish checkmate (in check + no moves) from
     * stalemate (not in check + no moves).
     */
    bool hasAnyLegalMove();

    /** Take aPiece off the board and into our captured-pieces set. */
    void capture(Piece* aPiece);

    /**
     * Register a newly created piece (e.g. promotion) with this player.
     * It is added to myPieces so check-detection and legal-move scanning
     * will include it.
     */
    void addPiece(Piece* aPiece);

    /** Print the player's current score and list of captured pieces. */
    void printScore() const;

    string getName()  const;
    bool   isWhite()  const;
    int    score()    const;

    set<Piece*>* myPieces() const;
    King* myKing()   const;

private:
    string        _name;
    bool          _isWhite;
    set<Piece*>& _myPieces;
    set<Piece*>   _capturedPieces;
    King& _myKing;
};

#endif // PLAYER_H