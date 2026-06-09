#pragma once
#include<iostream>
#include<windows.h> //setconsoleCP for UTF-8 output
#include<iomanip>
using namespace std;


// --- Class for chessboard ---
class Board {
private:
    Piece* squares[8][8];
    int enPasRow = -1;
    int enPasCol = -1;


    void convert(const string& pole, int& row, int& col) {
        if (pole.length() != 2) {
            row = col = -1;
        }
        col = pole[0] - 'a';// 'b' - 'a' = 1
        row = (pole[1] - '1');
        if (row < 0 || row > 7 || col < 0 || col > 7) {
            row = col = -1;
        }
    }



public:
    Board() {
        // Setting an empty board
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++)
                squares[i][j] = nullptr;

        // Add Pawns
        for (int j = 0; j < 8; j++) {
            squares[1][j] = new Pawn(WHITE);
            //squares[1][1] = new Bishop(WHITE);
            squares[6][j] = new Pawn(BLACK);
        }

        // Add Kings
        squares[0][4] = new King(WHITE);
        squares[7][4] = new King(BLACK);

        // Add Queens
        squares[0][3] = new Queen(WHITE);
        squares[7][3] = new Queen(BLACK);

        // Add Rooks
        squares[0][0] = new Rook(WHITE);
        squares[0][7] = new Rook(WHITE);
        squares[7][0] = new Rook(BLACK);
        squares[7][7] = new Rook(BLACK);

        //Add Bishops
        squares[0][2] = new Bishop(WHITE);
        squares[7][2] = new Bishop(BLACK);
        squares[0][5] = new Bishop(WHITE);
        squares[7][5] = new Bishop(BLACK);

        // Add Knights
        squares[0][1] = new Knight(WHITE);
        squares[7][1] = new Knight(BLACK);
        squares[0][6] = new Knight(WHITE);
        squares[7][6] = new Knight(BLACK);

    }

    ~Board() {
        // Free the memory
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++)
                delete squares[i][j];
    }

    void draw() {
        for (int i = 7; i >= 0; i--) {
            cout << i + 1 << " ";
            for (int j = 0; j < 8; j++) {
                if (squares[i][j])
                    cout << squares[i][j]->getSymbol() << " ";
                else
                    cout << ". ";
            }
            cout << endl;
        }
        cout << "  a b c d e f g h\n";
    }

    //void movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    //
    //    //np 0 1 na 2 2
    //    cout << "\nWykonaj ruch: \n";
    //    cout << "Pole startowe: ";
    //    cin >> fromRow >> fromCol;
    //    cout << "Pole koncowe: ";
    //    cin >> toRow >> toCol;
    //    cout << endl;
    //
    //    if (!squares[fromRow][fromCol]) {
    //        cout << "Brak figury na polu startowym.\n";
    //    }
    //
    //    delete squares[toRow][toCol];
    //
    //    squares[toRow][toCol] = squares[fromRow][fromCol];
    //    squares[fromRow][fromCol] = nullptr;
    //
    //    system("cls");//czyszczenie ekranu konsoli, ma imitowac odswiezanie
    //}

    bool isKingInCheck(Color kingColor) {
        int kingRow = -1, kingCol = -1;
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (squares[i][j] && squares[i][j]->getType() == KING && squares[i][j]->getColor() == kingColor) {
                    kingRow = i;
                    kingCol = j;
                    break;
                }
            }
        }
        if (kingRow == -1) return false;

        // Check if any piece of the opposite color can make a move onto the square where the King is located
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (squares[i][j] && squares[i][j]->getColor() != kingColor) {
                    if (squares[i][j]->isValidMove(i, j, kingRow, kingCol, squares)) {
                        return true; // In check
                    }
                }
            }
        }
        return false; // Safe move
    }

    bool isSquareAttacked(int row, int col, Color byColor) {
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (squares[i][j] && squares[i][j]->getColor() == byColor) {
                    if (squares[i][j]->isValidMove(i, j, row, col, squares)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }


    bool movePiece() {
        string InitialSquare, LandingSquare;
        cout << "\nInsert move coordinates (e.g. b1 c3): ";
        cin >> InitialSquare >> LandingSquare;

        int fromRow, fromCol, toRow, toCol;
        convert(InitialSquare, fromRow, fromCol);
        convert(LandingSquare, toRow, toCol);

        // Check validity of user input (after conversion)
        if (fromRow == -1 || fromCol == -1 || toRow == -1 || toCol == -1) {
            cout << "Invalid notation.\n";
            Sleep(1500);
            return false;
        }

        // Check if the square is empty
        if (!squares[fromRow][fromCol]) {
            cout << "No piece on the initial square.\n";
            Sleep(1500);
            return false;
        }

        // Check if it's the right turn for piece of a chosen color
        extern int turnCounter;
        Color currentColor = (turnCounter % 2 == 1) ? WHITE : BLACK;
        if (squares[fromRow][fromCol]->getColor() != currentColor) {
            cout << "Can't move the same colour twice in a row!\n";
            Sleep(1500);
            return false;
        }

        ////Checking validity of the move for piece type on the initial square
        //if (!squares[fromRow][fromCol]->isValidMove(fromRow, fromCol, toRow, toCol, squares)) {
        //    cout << "Invalid move!\n";
        //    Sleep(1500);
        //    return false;
        //}

        //// Unless the move is invalid, free landing square -> copy pointer to landing square -> free starting square
        //delete squares[toRow][toCol];
        //squares[toRow][toCol] = squares[fromRow][fromCol];
        //squares[fromRow][fromCol] = nullptr;
        //return true;

        //Checking validity of the move for piece type on the initial square
        if (!squares[fromRow][fromCol]->isValidMove(fromRow, fromCol, toRow, toCol, squares)) {
            cout << "Invalid move!\n";
            Sleep(1500);
            return false;
        }

        if (squares[fromRow][fromCol]->getType() == KING) {
            // Check for Castling
            if (fromRow == toRow && abs(toCol - fromCol) == 2) {
                Color kingColor = squares[fromRow][fromCol]->getColor();
                Color enemyColor = (kingColor == WHITE) ? BLACK : WHITE;

                // Short Castle - to the right
                if (toCol - fromCol == 2) {
                    if (isSquareAttacked(fromRow, 4, enemyColor) ||
                        isSquareAttacked(fromRow, 5, enemyColor) ||
                        isSquareAttacked(fromRow, 6, enemyColor)) {
                        cout << "\nCastling forbidden: At least one of the squares is under attack.\n";
                        Sleep(1500);
                        return false;
                    }
                }
                // Long Castle - to the left
                else if (toCol - fromCol == -2) {
                    if (isSquareAttacked(fromRow, 4, enemyColor) ||
                        isSquareAttacked(fromRow, 3, enemyColor) ||
                        isSquareAttacked(fromRow, 2, enemyColor)) {
                        cout << "\nCastling forbidden: At least one of the squares is under attack.\n";
                        Sleep(1500);
                        return false;
                    }
                }
            }
        }


        // Temporary move
        Piece* revA = squares[fromRow][fromCol];
        Piece* revB = squares[toRow][toCol];
        PieceType getType = revA->getType();// necassary to save the piece type for later rook shuffle in castling ruleset

        squares[toRow][toCol] = revA;
        squares[fromRow][fromCol] = nullptr;

        // Check if King is in check
        if (isKingInCheck(revA->getColor())) {
            // Reverse the move
            squares[fromRow][fromCol] = revA;
            squares[toRow][toCol] = revB;
            cout << "Invalid move: The king would be in check.\n";
            Sleep(1500);
            return false;
        }

        Piece* piece = squares[toRow][toCol];
        Color color = piece->getColor();// Save the color so that the piece pointer can be deleted

        // Pawn promotion
        if (piece->getType() == PAWN && ((color == WHITE && toRow == 7) || (color == BLACK && toRow == 0))) {
            char promoteTo;
            cout << "Promote to (Q - queen, R - rook, B - bishop, N - knight): ";
            cin >> promoteTo;
            delete piece;
            switch (promoteTo) {
            case 'Q': squares[toRow][toCol] = new Queen(color); break;
            case 'R': squares[toRow][toCol] = new Rook(color); break;
            case 'B': squares[toRow][toCol] = new Bishop(color); break;
            case 'N': squares[toRow][toCol] = new Knight(color); break;
            default: squares[toRow][toCol] = new Queen(color);
            }
        }
        //// En passant DO NOT TURN ON
        //enPasRow = -1;
        //enPasCol = -1;

        //if (revA->getType() == PAWN && abs(toRow - fromRow) == 2 && fromCol == toCol) {
        //    enPasRow = (fromRow + toRow) / 2;
        //    enPasCol = fromCol;
        //}
        //if (revA->getType() == PAWN && toRow == enPasRow && toCol == enPasCol && revB == nullptr) {
        //    int capturedPawnRow = (revA->getColor() == WHITE) ? toRow - 1 : toRow + 1;
        //    delete squares[capturedPawnRow][toCol];
        //    squares[capturedPawnRow][toCol] = nullptr;
        //}


        // Short Castle
        if (getType == KING && fromRow == 0 && toRow == fromRow && toCol - fromCol == 2) { // White
            squares[0][5] = squares[0][7]; // rook shuffle from h1 to f1
            squares[0][7] = nullptr;
        }
        if (getType == KING && fromRow == 7 && toRow == fromRow && toCol - fromCol == 2) { // Black
            squares[7][5] = squares[7][7]; // from h8 to f8
            squares[7][7] = nullptr;
        }

        // Long Castle
        if (getType == KING && fromRow == 0 && toRow == fromRow && toCol - fromCol == -2) { // White
            squares[0][3] = squares[0][0]; // rook shuffle from a1 to d1
            squares[0][0] = nullptr;
        }
        if (getType == KING && fromRow == 7 && toRow == fromRow && toCol - fromCol == -2) { // Black
            squares[7][3] = squares[7][0]; // from a8 to d8
            squares[7][0] = nullptr;
        }


        // Unless move is invalid, return true and draw the move
        if (revB) delete revB;
        squares[toRow][toCol]->setHasMoved(true);
        return true;


    }

    bool hasAnyLegalMove(Color color) {
        for (int fromRow = 0; fromRow < 8; ++fromRow) {
            for (int fromCol = 0; fromCol < 8; ++fromCol) {
                Piece* piece = squares[fromRow][fromCol];
                if (piece && piece->getColor() == color) {
                    for (int toRow = 0; toRow < 8; ++toRow) {
                        for (int toCol = 0; toCol < 8; ++toCol) {
                            if (piece->isValidMove(fromRow, fromCol, toRow, toCol, squares)) {
                                // Make temporary move
                                Piece* captured = squares[toRow][toCol];
                                squares[toRow][toCol] = piece;
                                squares[fromRow][fromCol] = nullptr;
                                bool inCheck = isKingInCheck(color);
                                // Takeback
                                squares[fromRow][fromCol] = piece;
                                squares[toRow][toCol] = captured;
                                if (!inCheck) {
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }
        return false;
    }

    bool isCheckmate(Color color) {
        return isKingInCheck(color) && !hasAnyLegalMove(color);
    }

    bool isStalemate(Color color) {
        return !isKingInCheck(color) && !hasAnyLegalMove(color);
    }



};
