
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

    void initializePieces();

public:
    Board();

    void draw(sf::RenderWindow& window) const;

    void handleClick(int mouseX, int mouseY);

    void movePiece(int fromRow, int fromCol,
                   int toRow, int toCol);
};

