
#include "Board.h"
#include <utility>
#include <stdexcept>

Board::Board()
{
    if (!font.openFromFile(
        "C:/Windows/Fonts/seguisym.ttf"))
    {
        throw std::runtime_error("Font loading failed");
    }

    initializePieces();
}

void Board::initializePieces()
{
    // Black pieces
    squares[0][0] = std::make_unique<Rook>(Color::Black);
    squares[0][1] = std::make_unique<Knight>(Color::Black);
    squares[0][2] = std::make_unique<Bishop>(Color::Black);
    squares[0][3] = std::make_unique<Queen>(Color::Black);
    squares[0][4] = std::make_unique<King>(Color::Black);
    squares[0][5] = std::make_unique<Bishop>(Color::Black);
    squares[0][6] = std::make_unique<Knight>(Color::Black);
    squares[0][7] = std::make_unique<Rook>(Color::Black);

    // White pieces
    squares[7][0] = std::make_unique<Rook>(Color::White);
    squares[7][1] = std::make_unique<Knight>(Color::White);
    squares[7][2] = std::make_unique<Bishop>(Color::White);
    squares[7][3] = std::make_unique<Queen>(Color::White);
    squares[7][4] = std::make_unique<King>(Color::White);
    squares[7][5] = std::make_unique<Bishop>(Color::White);
    squares[7][6] = std::make_unique<Knight>(Color::White);
    squares[7][7] = std::make_unique<Rook>(Color::White);

    // Pawns
    for (int col = 0; col < SIZE; col++)
    {
        squares[1][col] =
            std::make_unique<Pawn>(Color::Black);

        squares[6][col] =
            std::make_unique<Pawn>(Color::White);
    }
}

void Board::draw(sf::RenderWindow& window) const
{
    const sf::Color light(240, 217, 181);
    const sf::Color dark(181, 136, 99);

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            float x = col * CELL_SIZE;
            float y = row * CELL_SIZE;

            sf::RectangleShape square(
                {CELL_SIZE, CELL_SIZE});

            square.setPosition({x, y});

            square.setFillColor(
                (row + col) % 2 == 0 ? light : dark);

            // Highlight selected square
            if (row == selectedRow && col == selectedCol)
            {
                square.setFillColor(sf::Color(106, 168, 79));
            }

            window.draw(square);
            
            // Highlight possible moves green dots 
            if (selectedRow != -1 &&
                isLegalMove(selectedRow, selectedCol, row, col))
            {
                if (!squares[row][col])
                {
                    // Green dot for empty destination
                    sf::CircleShape dot(10.0f);

                    dot.setFillColor(sf::Color(40, 140, 60, 180));
                    dot.setOrigin({10.0f, 10.0f});

                    dot.setPosition({
                        x + CELL_SIZE / 2,
                        y + CELL_SIZE / 2
                    });

                    window.draw(dot);
                }
                else
                {
                    // Green border for possible capture
                    sf::RectangleShape border({
                        CELL_SIZE, CELL_SIZE
                    });

                    border.setPosition({x, y});
                    border.setFillColor(sf::Color::Transparent);
                    border.setOutlineColor(sf::Color(40, 140, 60));
                    border.setOutlineThickness(-5.0f);

                    window.draw(border);
                }
            }
            if (squares[row][col])
            {
                sf::Text text(font);

                text.setString(sf::String(
                    squares[row][col]->getSymbol()));

                text.setCharacterSize(65);

                bool white =
                    squares[row][col]->getColor()
                    == Color::White;

                text.setFillColor(
                    white ? sf::Color::White
                          : sf::Color::Black);

                text.setOutlineColor(
                    white ? sf::Color::Black
                          : sf::Color::White);

                text.setOutlineThickness(0.8f);

                // Center the piece inside the square
                auto bounds = text.getLocalBounds();

                text.setOrigin({
                    bounds.position.x + bounds.size.x / 2,
                    bounds.position.y + bounds.size.y / 2
                });

                text.setPosition({
                    x + CELL_SIZE / 2,
                    y + CELL_SIZE / 2
                });

                window.draw(text);
            }
        }
    }
}


void Board::handleClick(int mouseX, int mouseY)
{
    // Ignore clicks outside the board
    if (mouseX < 0 || mouseY < 0 ||
        mouseX >= SIZE * CELL_SIZE ||
        mouseY >= SIZE * CELL_SIZE)
    {
        return;
    }

    // Convert pixel coordinates to board coordinates
    int col = mouseX / CELL_SIZE;
    int row = mouseY / CELL_SIZE;

    // Case 1: No piece is currently selected
    if (selectedRow == -1)
    {
        if (squares[row][col] &&
            squares[row][col]->getColor() == currentTurn)
        {
            selectedRow = row;
            selectedCol = col;
        }

        return;
    }

    // Case 2: Click on the same piece to deselect
    if (row == selectedRow && col == selectedCol)
    {
        selectedRow = -1;
        selectedCol = -1;

        return;
    }

    // Case 3: Select another piece of the same color
    if (squares[row][col] &&
        squares[row][col]->getColor() ==
        squares[selectedRow][selectedCol]->getColor())
    {
        selectedRow = row;
        selectedCol = col;

        return;
    }

    // Case 4: Move the selected piece
    if (!isLegalMove(selectedRow, selectedCol, row, col))
    {
        return;
    }

    movePiece(selectedRow, selectedCol, row, col);
    currentTurn = currentTurn == Color::White
              ? Color::Black
              : Color::White; 
              
    // Clear selection after movement
    selectedRow = -1;
    selectedCol = -1;
}


void Board::movePiece(int fromRow, int fromCol,
                      int toRow, int toCol)
{
    squares[toRow][toCol] =
        std::move(squares[fromRow][fromCol]);
}

bool Board::isPathClear(int fr, int fc,
                        int tr, int tc) const
{
    int rowStep = (tr > fr) - (tr < fr);
    int colStep = (tc > fc) - (tc < fc);

    int row = fr + rowStep;
    int col = fc + colStep;

    while (row != tr || col != tc)
    {
        if (squares[row][col])
            return false;

        row += rowStep;
        col += colStep;
    }

    return true;
}

bool Board::isLegalMove(int fr, int fc,
                        int tr, int tc) const
{
    // Check board boundaries
    if (fr < 0 || fr >= SIZE || fc < 0 || fc >= SIZE ||
        tr < 0 || tr >= SIZE || tc < 0 || tc >= SIZE)
        return false;

    const Piece* piece = squares[fr][fc].get();
    const Piece* target = squares[tr][tc].get();

    if (!piece)
        return false;

    // Check current player's turn
    if (piece->getColor() != currentTurn)
        return false;

    // Cannot capture own piece
    if (target && target->getColor() == piece->getColor())
        return false;

    // Cannot capture the king
    if (dynamic_cast<const King*>(target))
        return false;

    // Check basic movement pattern
    if (!piece->isValidMove(fr, fc, tr, tc))
        return false;

    // Special pawn restrictions
    if (dynamic_cast<const Pawn*>(piece))
    {
        if (fc == tc)
        {
            // Forward movement requires empty square
            if (target)
                return false;

            return isPathClear(fr, fc, tr, tc);
        }

        // Diagonal movement requires enemy piece
        return target != nullptr;
    }

    // Knights can jump over pieces
    if (dynamic_cast<const Knight*>(piece))
        return true;

    // All other pieces require a clear path
    return isPathClear(fr, fc, tr, tc);
}