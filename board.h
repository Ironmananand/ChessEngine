
#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include "Piece.h"

class Board
{
private:
    static constexpr int SIZE = 8;
    static constexpr float CELL_SIZE = 80.0f;

    std::unique_ptr<Piece> squares[SIZE][SIZE];

    sf::Font font;

    // Selected piece position
    int selectedRow = -1;
    int selectedCol = -1;

    Color currentTurn = Color::White;

    int enPassantRow = -1;
    int enPassantCol = -1;

    bool gameOver = false;

    bool hasLegalMoves();
    void updateGameStatus();

    sf::String gameStatus = "White's turn";


    bool isPathClear(int fr, int fc, int tr, int tc) const;

    bool isLegalMove(int fr, int fc, int tr, int tc);
    bool isSquareAttacked(int row, int col,
                      Color attackerColor) const;

    bool isInCheck(Color color) const;

    bool isKingSafeAfterMove(int fr, int fc,
                            int tr, int tc);
    void initializePieces();
    void promotePawn(int row, int col);
    bool canCastle(int fr, int fc, int tr, int tc);
    bool isInsufficientMaterial() const;
    bool isEnPassant(int fr, int fc, int tr, int tc) const;


public:
    Board();
    sf::String getGameStatus() const
    {
        return gameStatus;
    }
    void draw(sf::RenderWindow& window);

    void handleClick(int mouseX, int mouseY);

    void movePiece(int fromRow, int fromCol,
                   int toRow, int toCol);
};

