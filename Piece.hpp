#pragma once
#include<iostream>
using namespace std;

enum Color { WHITE, BLACK };
enum PieceType { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

// --- Klasa bazowa Piece ---
class Piece {
protected:
    Color color;
    bool hasMoved = false;// flag for checking validity of castling

public:
    Piece(Color c) : color(c) {}
    virtual ~Piece() {}

    Color getColor() const { return color; }
    bool getHasMoved() const { return hasMoved; }
    void setHasMoved(bool moved) { hasMoved = moved; }


    virtual bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, Piece* board[8][8]) const = 0;
    virtual string getSymbol() const = 0;
    virtual PieceType getType() const = 0;
    
};



// --- Klasy pochodne ---

class Knight : public Piece {
public:
    Knight(Color c) : Piece(c) {}

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, Piece* board[8][8]) const override {
        // Vertical +/- 1, horizontal +/- 2
        if (abs(fromRow - toRow) == 1 && abs(fromCol - toCol) == 2 && (board[toRow][toCol] == nullptr || board[toRow][toCol]->getColor() != getColor())) return true;
        // Horizontal +/- 1, vertical +/- 2
        if (abs(fromCol - toCol) == 1 && abs(fromRow - toRow) == 2 && (board[toRow][toCol] == nullptr || board[toRow][toCol]->getColor() != getColor())) return true;

        return false;
    }

    string getSymbol() const override {
        return color == WHITE ? u8"\u265E" : u8"\u2658";
    }

    PieceType getType() const override { return KNIGHT; }
};

class Bishop : public Piece {
public:
    Bishop(Color c) : Piece(c) {}

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, Piece* board[8][8]) const override {
        if (abs(toRow - fromRow) != abs(toCol - fromCol)) return false;
        
        int rowStep = (toRow > fromRow) ? 1 : -1;
        int colStep = (toCol > fromCol) ? 1 : -1;
        int row = fromRow + rowStep;
        int col = fromCol + colStep;

        // Checking space in between
        while (row != toRow && col != toCol) {
            if (board[row][col] != nullptr)
                return false;
            row += rowStep;
            col += colStep;
        }
        return (board[toRow][toCol] == nullptr || board[toRow][toCol]->getColor() != getColor());
       /* if ((fromRow + fromCol) % 2 == 0 && (toRow + toCol) % 2 == 0) return true;
        if ((fromRow + fromCol) % 2 == 1 && (toRow + toCol) % 2 == 1) return true;*/
    }

    string getSymbol() const override {
        return color == WHITE ? u8"\u265D" : u8"\u2657";
    }

    PieceType getType() const override { return BISHOP; }
};

class Rook : public Piece {
public:
    Rook(Color c) : Piece(c) {}

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, Piece* board[8][8]) const override {
        if (fromRow != toRow && fromCol != toCol)
            return false;

        // Check if the way is blocked
        if (fromRow == toRow) {
            int step = (toCol > fromCol) ? 1 : -1;
            for (int col = fromCol + step; col != toCol; col += step) {
                if (board[fromRow][col] != nullptr)
                    return false;
            }
        }
        else {
            int step = (toRow > fromRow) ? 1 : -1;
            for (int row = fromRow + step; row != toRow; row += step) {
                if (board[row][fromCol] != nullptr)
                    return false;
            }
        }

        return (board[toRow][toCol] == nullptr || board[toRow][toCol]->getColor() != getColor());
    }

    string getSymbol() const override {
        return color == WHITE ? u8"\u265C" : u8"\u2656";
    }

    PieceType getType() const override { return ROOK; }
};

class Queen : public Piece {
public:
    Queen(Color c) : Piece(c) {}

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, Piece* board[8][8]) const override {
        // Horizontal move
        if (fromRow == toRow) {
            int step = (toCol > fromCol) ? 1 : -1;
            for (int col = fromCol + step; col != toCol; col += step) {
                if (board[fromRow][col] != nullptr)
                    return false;
            }
        }
        // Vertical move
        else if (fromCol == toCol) {
            int step = (toRow > fromRow) ? 1 : -1;
            for (int row = fromRow + step; row != toRow; row += step) {
                if (board[row][fromCol] != nullptr)
                    return false;
            }
        }
        // Diagonal move
        else if (abs(toRow - fromRow) == abs(toCol - fromCol)) {
            int rowStep = (toRow > fromRow) ? 1 : -1;
            int colStep = (toCol > fromCol) ? 1 : -1;
            int row = fromRow + rowStep;
            int col = fromCol + colStep;
            while (row != toRow && col != toCol) {
                if (board[row][col] != nullptr)
                    return false;
                row += rowStep;
                col += colStep;
            }
        }
        else {
            return false; // Invalid by default
        }
        return (board[toRow][toCol] == nullptr || board[toRow][toCol]->getColor() != getColor());
    }

    string getSymbol() const override {
        return color == WHITE ? u8"\u265B" : u8"\u2655";
    }

    PieceType getType() const override { return QUEEN; }
};

class King : public Piece {
public:
    King(Color c) : Piece(c) {}

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, Piece* board[8][8]) const override {
        if (board[toRow][toCol] != nullptr && board[toRow][toCol]->getColor() == getColor()) return false;
        if (abs(fromRow - toRow) == 1 && (fromCol == toCol || fromCol - toCol == 1 || fromCol - toCol == -1)) return true;
        if (abs(fromCol - toCol) == 1 && fromRow == toRow) return true;

        //dodaj roszade krotka - licznik posuniec krola, wiezy, sprawdzenie czy nie przechodzi przez szacha, sprawdzenie czy nie ma szacha, sprawdzenie czy wszystkie pola pomiedzy sa wolne

        if (
            fromRow == toRow &&
            toCol - fromCol == 2 &&
            !getHasMoved() &&
            board[fromRow][5] == nullptr &&
            board[fromRow][6] == nullptr &&
            board[fromRow][7] != nullptr &&
            board[fromRow][7]->getType() == ROOK &&
            board[fromRow][7]->getColor() == getColor() &&
            !board[fromRow][7]->getHasMoved()
            ) {
            return true;
        }


        //dodaj roszade dluga
        if (
            fromRow == toRow &&
            toCol - fromCol == -2 &&
            !getHasMoved() &&
            board[fromRow][3] == nullptr &&
            board[fromRow][2] == nullptr &&
            board[fromRow][1] == nullptr &&
            board[fromRow][0] != nullptr &&
            board[fromRow][0]->getType() == ROOK &&
            board[fromRow][0]->getColor() == getColor() &&
            !board[fromRow][0]->getHasMoved()
            ) {
            return true;
        }


        //SPRAWDZ CZY JEST MAT!!!

        return false;//najdziwniejszy blad jaki widzialem do tej pory, bez default false gdy figura, np. wieza po promocji z c7 na d8 nie mogla byc zbita przez krola na e8 bo rzekomo "po wykonaniu ruchu byl w szachu"
    }

    string getSymbol() const override {
        return color == WHITE ? u8"\u265A" : u8"\u2654";
    }

    PieceType getType() const override { return KING; }
};

class Pawn : public Piece {
public:
    Pawn(Color c) : Piece(c) {}

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, Piece* board[8][8]) const override {
        int dir = (getColor() == WHITE) ? 1 : -1;
        // Standard move
        if (fromCol == toCol && toRow - fromRow == dir && board[toRow][toCol] == nullptr)
            return true;
        // Standard capture
        if (abs(fromCol - toCol) == 1 && toRow - fromRow == dir && board[toRow][toCol] != nullptr &&
            board[toRow][toCol]->getColor() != getColor())
            return true;
        // First move
        if (fromCol == toCol && ((getColor() == WHITE && fromRow == 1 && toRow == 3) ||
            (getColor() == BLACK && fromRow == 6 && toRow == 4)) &&
            board[(fromRow + toRow) / 2][toCol] == nullptr && board[toRow][toCol] == nullptr)
            return true;

        //dodaj bicie w przlocie



        //dodaj promocje
        //if (board[fromRow][fromCol] != nullptr && toRow == 7 && board[fromRow][fromCol]->getColor() == WHITE) {
        //    char promoteTo;
        //    cout << "Promote to (Q - queen, R - rook, B - bishop, N - knight): ";
        //    cin >> promoteTo;
        //    switch (promoteTo) {
        //    case 'Q':
        //        board[fromRow][fromCol] = nullptr;
        //        board[fromRow][fromCol] = new Queen(WHITE);
        //        break;
        //    case 'R':
        //        board[fromRow][fromCol] = nullptr;
        //        board[fromRow][fromCol] = new Rook(WHITE);
        //        break;
        //    case 'B':
        //        board[fromRow][fromCol] = nullptr;
        //        board[fromRow][fromCol] = new Bishop(WHITE);
        //        break;
        //    case 'N':
        //        board[fromRow][fromCol] = nullptr;
        //        board[fromRow][fromCol] = new Knight(WHITE);
        //        break;
        //    }
        //}



        return false;
    }

    string getSymbol() const override {
        return color == WHITE ? u8"\u265F" : u8"\u2659";
    }

    PieceType getType() const override { return PAWN; }
};
