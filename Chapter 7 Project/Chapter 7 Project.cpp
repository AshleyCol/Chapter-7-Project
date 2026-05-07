#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

void initializeBoard(char board[3][3]);
void displayBoard(char board[3][3]);
void placeToken(int player);
void getLocation(int& row, int& column, char board[3][3]);
string checkForWinner(char token);
string getBoardState(int playerToken);


char mainBoard[3][3];
bool winner = false;

// MAIN FUNCTION
int main()
{
    int playerTurn = 1;
    string currentState;

    initializeBoard(mainBoard);

    displayBoard(mainBoard);



    while (!winner) {
        placeToken(playerTurn);

        currentState = getBoardState(playerTurn);

        if (currentState == "PLAY") {
            if (playerTurn == 1) {
                playerTurn = 2;
            }
            else {
                playerTurn = 1;
            }
        }
        else {
            winner = true;
        }


        displayBoard(mainBoard);


    }
    
    cout << "****************************" << endl;

    if (currentState == "X_WIN") {
        cout << "Player 1 Wins!";
        return 0;
    }
    else if (currentState == "O_WIN") {
        cout << "Player 2 Wins!";
        return 0;
    }
    else {
        cout << "It's a draw!";
        return 0;
    }

}

// Set board to blank
void initializeBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int a = 0; a < 3; a++) {
            board[i][a] = '*';
        }
    }
}

//Display board to user
void displayBoard(char board[3][3]) {
    cout << setw(8) << "1" << setw(5) << "2" << setw(5) << "3" << endl;
    cout << "     --------------" << endl;

    for (int i = 0; i < 3; i++) {
        cout << i + 1 << " |";
        for (int a = 0; a < 3; a++) {
            cout << setw(5) << board[i][a];

        }
        cout << endl;
    }

    cout << endl << endl << "(Hit enter to continue)";
    cin.get();
    cin.ignore();
    return;
}

//Get user's placement and update main board
void placeToken(int player) {
    int playerRow;
    int playerColumn;

    cout << "Player " << player << "'s turn" << endl;

    getLocation(playerRow, playerColumn, mainBoard);

    if (player == 1) {
        mainBoard[playerRow - 1][playerColumn - 1] = 'X';
    }
    else {
        mainBoard[playerRow - 1][playerColumn - 1] = 'O';
    }

}

// ask user for where they want the token to go
void getLocation(int& row, int& column, char board[3][3]) {
    cout << "Enter row number (1, 2, 3): " << endl;
    cin >> row;
    cout << "Enter column number(1, 2, 3) : " << endl;
    cin >> column;
    if (board[row-1][column-1] == '*') {
        return;
    }
    else {
        cout << "Already taken! Please pick different space." << endl;
        getLocation(row, column, board);
    }

}

// check if the curretn player has won
string getBoardState(int playerToken) {
    char whichToken;
    string state;
    
    if (playerToken == 1) {
        whichToken = 'X';
    }
    else {
        whichToken = 'O';
    }

    state = checkForWinner(whichToken);

    if (state == "WINNER") {
        if (playerToken == 1) {
            return "X_WIN";
        }
        else {
            return "O_WIN";
        }
    }
    else if (state == "NO_SPACE") {
        return "TIE";
    }
    else {
        return "PLAY";
    }

}

string checkForWinner(char token) {
    int counter = 0;


    for (int i = 0; i < 3; i++) {
        for (int a = 0; a < 3; a++) {
            if (mainBoard[i][a] == token) {
                ++counter;
            }
        }
        if (counter == 3) {
            return "WINNER";

        }
        counter = 0;
    }

    for (int i = 0; i < 3; i++) {
        for (int a = 0; a < 3; a++) {
            if (mainBoard[a][i] == token) {
                ++counter;
            }
        }
        if (counter == 3) {
            return "WINNER";

        }
        counter = 0;
    }


    if (mainBoard[0][0] == token && mainBoard[1][1] == token && mainBoard[2][2] == token) {
        return "WINNER";
    }


    if (mainBoard[2][0] == token && mainBoard[1][1] == token && mainBoard[0][2] == token) {
        return "WINNER";
    }

    counter = 0;

    for (int i = 0; i < 3; i++) {
        for (int a = 0; a < 3; a++) {
            if (mainBoard[i][a] != '*') {
                ++counter;
            }
        }
    }
    if (counter == 9) {
        return "NO_SPACE";
    }

    return "SPACE_LEFT";
}