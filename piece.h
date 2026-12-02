
#pragma once

enum class Color
{
    White,
    Black
};

class Piece
{
protected:
    Color color;

public:
    explicit Piece(Color c) : color(c) {}

    virtual ~Piece() = default;

    Color getColor() const
    {
        return color;
    }

    virtual wchar_t getSymbol() const = 0;
};

class King : public Piece
{
public:
    King(Color c) : Piece(c) {}

    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2654' : L'\u265A';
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
};

class Rook : public Piece
{
public:
    Rook(Color c) : Piece(c) {}

    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2656' : L'\u265C';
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
};

class Knight : public Piece
{
public:
    Knight(Color c) : Piece(c) {}

    wchar_t getSymbol() const override
    {
        return color == Color::White ? L'\u2658' : L'\u265E';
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
};
