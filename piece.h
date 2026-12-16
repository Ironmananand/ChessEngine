// to avoid redidfinition error 
#pragma once
#include <cmath>

// user defined data type for color of pieces 
enum class Color
{
    White,
    Black
};

// the main abstract base class 
class Piece
{
protected:
    Color color;
    bool hasMoved = false;
public:
    bool getHasMoved() const
    {
        return hasMoved;
    }
    // updates the hasMoved variable to true when a piece is moved
    void markMoved()
    {
        hasMoved = true;
    }
    // parametrised constructor to initialize the color of the piece
    explicit Piece(Color c) : color(c) {}
    // virtual destructor ensures that derived class destructors are called correctly when deleting through a base class pointer
    virtual ~Piece() = default;

    // getter for using the piece color outside the class
    Color getColor() const
    {
        return color;
    }
    // the pure virtual functions 
    virtual wchar_t getSymbol() const = 0;
    virtual bool isValidMove(int fromRow, int fromCol,
                         int toRow, int toCol) const = 0;
};


class King : public Piece
{
public:
    King(Color c) : Piece(c) {}
    // override keyword tells compiler to oveerride the virtual function of the base class
    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2654' : L'\u265A';
    }
    // fr = from row, fc = from column, tr = to row, tc = to column
    bool isValidMove(int fr, int fc, int tr, int tc) const override
{
    int dr = std::abs(tr - fr);
    int dc = std::abs(tc - fc);
    // to ensure king moves only one square in any direction and not staying in the same position
    return dr <= 1 && dc <= 1 && (dr + dc > 0);
}
};

class Queen : public Piece
{
public:
    Queen(Color c) : Piece(c) {}

    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2655' : L'\u265B';
    }
    bool isValidMove(int fr, int fc, int tr, int tc) const override
{
    int dr = std::abs(tr - fr);
    int dc = std::abs(tc - fc);

    return (dr + dc > 0) &&
           (dr == dc || dr == 0 || dc == 0);
}
};

class Rook : public Piece
{
public:
    Rook(Color c) : Piece(c) {}

    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2656' : L'\u265C';
    }
    bool isValidMove(int fr, int fc, int tr, int tc) const override
{
    return (fr == tr && fc != tc) ||
           (fc == tc && fr != tr);
}
};

class Bishop : public Piece
{
public:
    Bishop(Color c) : Piece(c) {}

    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2657' : L'\u265D';
    }
    bool isValidMove(int fr, int fc, int tr, int tc) const override
{
    return fr != tr &&
           std::abs(tr - fr) == std::abs(tc - fc);
}
};

class Knight : public Piece
{
public:
    Knight(Color c) : Piece(c) {}

    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2658' : L'\u265E';
    }
    bool isValidMove(int fr, int fc, int tr, int tc) const override
{
    int dr = std::abs(tr - fr);
    int dc = std::abs(tc - fc);

    return (dr == 2 && dc == 1) ||
           (dr == 1 && dc == 2);
}
};

class Pawn : public Piece
{
public:
    Pawn(Color c) : Piece(c) {}

    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2659' : L'\u265F';
    }
    bool isValidMove(int fr, int fc, int tr, int tc) const override
{
    int direction = color == Color::White ? -1 : 1;
    int startRow = color == Color::White ? 6 : 1;

    int dr = tr - fr;
    int dc = std::abs(tc - fc);

    // Single forward move or potential diagonal capture
    if (dr == direction && dc <= 1)
        return true;

    // Double move from starting position
    return fr == startRow &&
           dr == 2 * direction && dc == 0;
}
};
