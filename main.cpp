#include"Piece.hpp"
#include"Board.hpp"

int turnCounter{ 1 }, moveCounter{ 1 };


int main() {
    SetConsoleOutputCP(CP_UTF8);
    Board board;

    board.draw();

    while (1)
    {
        cout << "\nMove number: " << moveCounter;
        if (turnCounter % 2 == 1) cout << "\nWhite's turn";
        else cout << "\nBlack's turn";

        if (board.movePiece()) {
            system("cls");
            board.draw();
            Color nextColor = (turnCounter % 2 == 1) ? BLACK : WHITE;
            if (board.isCheckmate(nextColor)) {
                cout << "\nCheckmate. " << ((nextColor == WHITE) ? "Black" : "White") << " wins!\n";
                break;
            }
            if (board.isStalemate(nextColor)) {
                cout << "\nStalemate.\n";
                break;
            }
            if (turnCounter % 2 == 0) moveCounter++;
            turnCounter++;
        }
        // turn does not change unless move is valid
    }

    //cout << "\n\n\n♟♙ ♞♘ ♝♗ ♜♖ ♛♕ ♚♔\n\n"; //test szerokosci

    return 0;
}
