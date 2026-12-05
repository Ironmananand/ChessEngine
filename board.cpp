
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

void Board::draw(sf::RenderWindow& window) 
{
    const sf::Color light(240, 217, 181);
    const sf::Color dark(181, 136, 99);
    bool whiteInCheck = isInCheck(Color::White);
    bool blackInCheck = isInCheck(Color::Black);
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
            // Highlight king in check
            if (dynamic_cast<const King*>(squares[row][col].get()))
            {
                Color color = squares[row][col]->getColor();

                if ((color == Color::White && whiteInCheck) ||
                    (color == Color::Black && blackInCheck))
                {
                    square.setFillColor(sf::Color(210, 65, 65));
                }
            }

            window.draw(square);

            // Highlight possible moves green dots 
            if (selectedRow != -1 &&
                isLegalMove(selectedRow, selectedCol, row, col))
            {
                if (!squares[row][col] &&
                            !isEnPassant(selectedRow, selectedCol, row, col))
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
    if (gameOver)
        return;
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
    promotePawn(row, col);
    currentTurn = currentTurn == Color::White
              ? Color::Black
              : Color::White; 
              
    // Clear selection after movement
    selectedRow = -1;
    selectedCol = -1;

    updateGameStatus();
}


void Board::movePiece(int fromRow, int fromCol,
                      int toRow, int toCol)
{
    Piece* piece = squares[fromRow][fromCol].get();

    // Handle En Passant capture
    if (isEnPassant(fromRow, fromCol, toRow, toCol))
    {
        squares[fromRow][toCol].reset();
    }

    // Reset previous En Passant opportunity
    enPassantRow = -1;
    enPassantCol = -1;

    // Record pawn double-square movement
    if (dynamic_cast<Pawn*>(piece) &&
        fromCol == toCol &&
        std::abs(toRow - fromRow) == 2)
    {
        enPassantRow = (fromRow + toRow) / 2;
        enPassantCol = fromCol;
    }

    // Handle castling
    if (dynamic_cast<King*>(piece) &&
        fromRow == toRow &&
        std::abs(toCol - fromCol) == 2)
    {
        bool kingSide = toCol > fromCol;

        int rookFromCol = kingSide ? 7 : 0;
        int rookToCol = kingSide ? 5 : 3;

        squares[fromRow][rookToCol] =
            std::move(squares[fromRow][rookFromCol]);

        squares[fromRow][rookToCol]->markMoved();
    }

    // Move selected piece
    squares[toRow][toCol] =
        std::move(squares[fromRow][fromCol]);

    // Record movement
    squares[toRow][toCol]->markMoved();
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
                        int tr, int tc) 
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

    // Special case: Castling
    if (dynamic_cast<const King*>(piece) &&
        fr == tr && std::abs(tc - fc) == 2)
    {
        return canCastle(fr, fc, tr, tc);
    }

    // Check basic movement pattern
    if (!piece->isValidMove(fr, fc, tr, tc))
        return false;

    // Special pawn restrictions
    if (dynamic_cast<const Pawn*>(piece))
    {
        if (fc == tc)
        {
            if (target)
                return false;

            if (!isPathClear(fr, fc, tr, tc))
                return false;
        }
        else
        {
            if ((!target) && !isEnPassant(fr, fc, tr, tc))
                return false;
        }
    }
    else if (!dynamic_cast<const Knight*>(piece))
    {
        if (!isPathClear(fr, fc, tr, tc))
            return false;
    }

    // Final king safety validation
    return isKingSafeAfterMove(fr, fc, tr, tc);
    }

bool Board::isSquareAttacked(int row, int col,
                             Color attackerColor) const
{
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            const Piece* piece = squares[r][c].get();

            if (!piece || piece->getColor() != attackerColor)
                continue;

            // Pawns attack diagonally
            if (dynamic_cast<const Pawn*>(piece))
            {
                int direction =
                    attackerColor == Color::White ? -1 : 1;

                if (row - r == direction &&
                    std::abs(col - c) == 1)
                    return true;

                continue;
            }

            // Check geometric movement
            if (!piece->isValidMove(r, c, row, col))
                continue;

            // Knights do not require a clear path
            if (dynamic_cast<const Knight*>(piece))
                return true;

            if (isPathClear(r, c, row, col))
                return true;
        }
    }

    return false;
}

bool Board::isInCheck(Color color) const
{
    Color opponent = color == Color::White
                     ? Color::Black
                     : Color::White;

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            const Piece* piece = squares[row][col].get();

            if (piece &&
                piece->getColor() == color &&
                dynamic_cast<const King*>(piece))
            {
                return isSquareAttacked(row, col, opponent);
            }
        }
    }

    return false;
}

bool Board::isKingSafeAfterMove(int fr, int fc,
                                int tr, int tc)
{
    Color color = squares[fr][fc]->getColor();

    bool enPassant = isEnPassant(fr, fc, tr, tc);

    // Save destination piece
    auto capturedPiece = std::move(squares[tr][tc]);

    // Save En Passant captured pawn
    std::unique_ptr<Piece> capturedPawn;

    if (enPassant)
    {
        capturedPawn = std::move(squares[fr][tc]);
    }

    // Temporarily perform move
    squares[tr][tc] = std::move(squares[fr][fc]);

    // Check king safety
    bool safe = !isInCheck(color);

    // Restore moving piece
    squares[fr][fc] = std::move(squares[tr][tc]);

    // Restore destination piece
    squares[tr][tc] = std::move(capturedPiece);

    // Restore En Passant captured pawn
    if (enPassant)
    {
        squares[fr][tc] = std::move(capturedPawn);
    }

    return safe;
}

bool Board::hasLegalMoves()
{
    for (int fr = 0; fr < SIZE; fr++)
    {
        for (int fc = 0; fc < SIZE; fc++)
        {
            if (!squares[fr][fc] ||
                squares[fr][fc]->getColor() != currentTurn)
            {
                continue;
            }

            for (int tr = 0; tr < SIZE; tr++)
            {
                for (int tc = 0; tc < SIZE; tc++)
                {
                    if (isLegalMove(fr, fc, tr, tc))
                        return true;
                }
            }
        }
    }

    return false;
}

void Board::updateGameStatus()
{
    bool inCheck = isInCheck(currentTurn);
    bool canMove = hasLegalMoves();

    if (!canMove)
    {
        gameOver = true;

        if (inCheck)
        {
            gameStatus = currentTurn == Color::White
                ? "Checkmate! Black wins"
                : "Checkmate! White wins";
        }
        else
        {
            gameStatus = "Stalemate! Draw";
        }

        return;
    }
    // Check insufficient material
    if (isInsufficientMaterial())
    {
        gameOver = true;
        gameStatus = "Draw! Insufficient material";
        return;
    }
    if (currentTurn == Color::White)
    {
        gameStatus = inCheck
            ? "White's turn - CHECK!"
            : "White's turn";
    }
    else
    {
        gameStatus = inCheck
            ? "Black's turn - CHECK!"
            : "Black's turn";
    }
}


void Board::promotePawn(int row, int col)
{
    Piece* piece = squares[row][col].get();

    // Check whether the piece is a pawn
    if (!dynamic_cast<Pawn*>(piece))
        return;

    Color color = piece->getColor();

    // Check whether pawn reached the final rank
    if ((color == Color::White && row == 0) ||
        (color == Color::Black && row == 7))
    {
        squares[row][col] =
            std::make_unique<Queen>(color);
    }
}

bool Board::canCastle(int fr, int fc, int tr, int tc)
{
    Piece* king = squares[fr][fc].get();

    if (!dynamic_cast<King*>(king))
        return false;

    if (king->getHasMoved())
        return false;

    Color color = king->getColor();

    int homeRow = color == Color::White ? 7 : 0;

    // King must be on its original square
    if (fr != homeRow || tr != fr || fc != 4)
        return false;

    if (tc != 2 && tc != 6)
        return false;

    bool kingSide = tc == 6;

    int rookCol = kingSide ? 7 : 0;

    Piece* rook = squares[fr][rookCol].get();

    // Check corresponding rook
    if (!dynamic_cast<Rook*>(rook))
        return false;

    if (rook->getColor() != color ||
        rook->getHasMoved())
        return false;

    // Check empty squares between king and rook
    if (!isPathClear(fr, fc, fr, rookCol))
        return false;

    // King cannot castle while in check
    if (isInCheck(color))
        return false;

    int step = kingSide ? 1 : -1;

    // Check intermediate square
    if (!isKingSafeAfterMove(fr, fc, fr, fc + step))
        return false;

    // Simulate complete castling
    int rookDestination = fc + step;

    squares[fr][tc] = std::move(squares[fr][fc]);

    squares[fr][rookDestination] =
        std::move(squares[fr][rookCol]);

    bool safe = !isInCheck(color);

    // Restore original board
    squares[fr][fc] = std::move(squares[fr][tc]);

    squares[fr][rookCol] =
        std::move(squares[fr][rookDestination]);

    return safe;
}


bool Board::isInsufficientMaterial() const
{
    int whiteBishops = 0;
    int blackBishops = 0;
    int knights = 0;

    int whiteBishopSquare = -1;
    int blackBishopSquare = -1;

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            const Piece* piece = squares[row][col].get();

            // Ignore empty squares and kings
            if (!piece || dynamic_cast<const King*>(piece))
                continue;

            // Count bishops
            if (dynamic_cast<const Bishop*>(piece))
            {
                if (piece->getColor() == Color::White)
                {
                    whiteBishops++;
                    whiteBishopSquare = (row + col) % 2;
                }
                else
                {
                    blackBishops++;
                    blackBishopSquare = (row + col) % 2;
                }
            }
            else if (dynamic_cast<const Knight*>(piece))
            {
                knights++;
            }
            else
            {
                // Pawn, rook or queen exists
                return false;
            }
        }
    }

    int totalBishops = whiteBishops + blackBishops;

    // King vs King
    if (totalBishops == 0 && knights == 0)
        return true;

    // King + Bishop/Knight vs King
    if (totalBishops + knights == 1)
        return true;

    // King + Bishop vs King + Bishop
    // Both bishops on same-colored squares
    if (whiteBishops == 1 &&
        blackBishops == 1 &&
        knights == 0 &&
        whiteBishopSquare == blackBishopSquare)
    {
        return true;
    }

    return false;
}

bool Board::isEnPassant(int fr, int fc,
                        int tr, int tc) const
{
    const Piece* piece = squares[fr][fc].get();

    // Only pawns can perform En Passant
    if (!dynamic_cast<const Pawn*>(piece))
        return false;

    // Check En Passant destination
    if (tr != enPassantRow || tc != enPassantCol)
        return false;

    int direction =
        piece->getColor() == Color::White ? -1 : 1;

    // Check diagonal movement
    if (tr - fr != direction ||
        std::abs(tc - fc) != 1)
        return false;

    // Destination must be empty
    if (squares[tr][tc])
        return false;

    // Check adjacent opponent pawn
    const Piece* opponent = squares[fr][tc].get();

    if (!dynamic_cast<const Pawn*>(opponent))
        return false;

    return opponent->getColor() != piece->getColor();
}