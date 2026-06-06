#include <iostream>
#include <string>
#include <cstdlib>
#include <iomanip>
#include <ctime>
#include <windows.h>
#include <conio.h>
#include <fstream>
using namespace std;

int playerShipSizes[5] = {5, 4, 3, 3, 2};
int computerShipSizes[5] = {5, 4, 3, 3, 2};
bool playerShipSunk[5] = {false, false, false, false, false};
bool computerShipSunk[5] = {false, false, false, false, false};
string currentPlayerName = "";
int playerTurns = 6;
int computerTurns = 6;

void setColor(int textColor, int bgColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (bgColor << 4) | textColor);
}

void clearScreen() {
    system("CLS");
}

bool PlayerSunk[10][10];
bool ComputerSunk[10][10];

void clearBoard(char board[10][10]) {
    for (int r = 0; r < 10; ++r) {
        for (int c = 0; c < 10; ++c) {
            board[r][c] = '~';
        }
    }
}

void initializeBoard(char board[10][10]) {
    clearBoard(board);
}

char LeftBoard[10][10];   
char MiddleBoard[10][10]; 
char RightBoard[10][10];

void updateScore(int &score) {
    cout << "Player Score: " << score << endl;
}

void updateScore2(int &score) {
    cout << "Computer Score: " << score << endl;
}

void printSideRow(int row, char sideBoard[10][10], bool hideShips) {
    cout << row << " ";
    for (int i = 0; i < 10; ++i) {
        char cell = sideBoard[row][i];
        if (hideShips && (cell >= '1' && cell <= '5')) {
            cout << ". ";
        } else if (cell == 'X') {
            cout << "X ";
        } else if (cell == 'O') {
            cout << "O ";
        } else if (cell >= '1' && cell <= '5') {
            cout << "S ";
        } else {
            cout << ". ";
        }
    }
}

void printBoard(char board[10][10], bool hideShips) {
    cout << "    ENEMY BOARD";
    cout << "                                      Opponent";
    cout << "                                          PLAYER BOARD" << endl;

    cout << "  0 1 2 3 4 5 6 7 8 9      ";
    cout << "        0     1     2     3     4     5     6     7     8     9       ";
    cout << "  0 1 2 3 4 5 6 7 8 9" << endl;

    for (int row = 0; row < 10; row++) {

        if (row == 0) {
            cout << "                               +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
        } else {
            cout << "                               +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----¦" << endl;
        }

        printSideRow(row, LeftBoard, hideShips);
        cout << "     ";

        cout << "  " << row << " ¦";
        for (int col = 0; col < 10; col++) {
            char cell = board[row][col];

            if (cell >= '1' && cell <= '5') {
                setColor(9, 11);
                cout << "  S  ";
                setColor(7, 0);
            } else if (cell == 'X') {
                setColor(15, 12);
                cout << "  X  ";
                setColor(7, 0);
            } else if (cell == 'O') {
                setColor(0, 8);
                cout << "  O  ";
                setColor(7, 0);
            } else {
                setColor(7, 1);
                cout << "  ~  ";
                setColor(7, 0);
            }
            cout << "¦";
        }
        cout << "     ";

        printSideRow(row, RightBoard, false);

        cout << endl;
    }

    cout << "                               +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
}

void playerships(char board[10][10]) {
    int count = 0;

    while (count < 5) {
        initializeBoard(LeftBoard);
        initializeBoard(RightBoard);

        for (int r = 0; r < 10; ++r){
            for (int c = 0; c < 10; ++c){
                RightBoard[r][c] = board[r][c];
            }
        }
        clearScreen();
        for (int r = 0; r < 10; ++r){
            for (int c = 0; c < 10; ++c){
                MiddleBoard[r][c] = board[r][c];
            }
        }
        printBoard(MiddleBoard, false);

        cout << "=== PLACING SHIP " << (count + 1) << " OF 5 ===" << endl;
        

        int s; 
        s=count+1;
        int size;

        if (s == 1) {
            size = 5;
        } else if (s == 2){
            size = 4;
        } else if (s == 3){
            size = 3;
        } else if (s == 4) {
            size = 3;
        } else if (s == 5){
            size = 2;
        } else {
            continue;
        }
        int row, col, dir;
        cout << "Enter row col: ";
        cin >> row >> col;

        cout << "Enter direction (0=H, 1=V): ";
        cin >> dir;

        bool canplace = true;

        if (dir == 0 && col + size <= 10) {
            for (int i = 0; i < size; i++) {
                if (board[row][col + i] != '~') {
                    canplace = false;
                }
            }

            if (canplace) {
                for (int i = 0; i < size; i++) {
                    board[row][col + i] = '1' + count;
                }
                count++;
            }
        } else if (dir == 1 && row + size <= 10) {
            for (int i = 0; i < size; i++) {
                if (board[row + i][col] != '~') {
                    canplace = false;
                }
            }

            if (canplace) {
                for (int i = 0; i < size; i++) {
                    board[row + i][col] = '1' + count;
                }
                count++;
            }
        }
    }
}

void setRandomShips(char board[10][10]) {
    int Sizes[5] = {5, 4, 3, 3, 2};
    for (int s = 0; s < 5; s++) {
        int size = Sizes[s];
        bool placed = false;

        while (!placed) {
            int row = rand() % 10;
            int col = rand() % 10;
            int dir = rand() % 2;
            bool canplace = true;

            if (dir == 0 && col + size <= 10) {
                for (int i = 0; i < size; i++) {
                    if (board[row][col + i] != '~') {
                        canplace = false;
                    }
                }
                if (canplace) {
                    for (int i = 0; i < size; i++) {
                        board[row][col + i] = '1' + s;
                    }
                    placed = true;
                }
            } else if (dir == 1 && row + size <= 10) {
                for (int i = 0; i < size; i++) {
                    if (board[row + i][col] != '~'){
                        canplace = false;
                    }
                }
                if (canplace) {
                    for (int i = 0; i < size; i++) {
                        board[row + i][col] = '1' + s;
                    }
                    placed = true;
                }
            }
        }
    }
}

void checkAndSinkShip(char board[10][10], bool shipSunk[5], int &opponentTurns, string owner) {
    for (int s = 0; s < 5; s++) {
        if (shipSunk[s]) {
            continue;
        }
        
        char shipId = '1' + s;
        bool shipStillExists = false;
        
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (board[i][j] == shipId) {
                    shipStillExists = true;
                    break;
                }
            }
            if (shipStillExists) {
                break;
            }
        }
        
        if (!shipStillExists) {
            shipSunk[s] = true;
            opponentTurns--;
            cout <<  owner << "'s SHIP " << (s+1) << " SUNK!" << endl;
            cout << "Opponent loses 1 turn! Turns remaining: " << opponentTurns << endl;
        }
    }
}

void playerAttack(char computerBoard[10][10], int &playerScore) {
    int row, col;
    cout << "YOUR TURN (Attacks: " << playerTurns << ")" << endl;
    cout << "Computer Turns Remaining: " << computerTurns << endl;
    
    for (int i = 0; i < playerTurns; i++) {
        bool valid = false;
        while (!valid) {
            cout << "Attack " << (i+1) << " - Enter row col: ";
            cin >> row >> col;

            if (row < 0 || col < 0 || row > 9 || col > 9) {
                cout << "Invalid coordinates! Try again." << endl;
                continue;
            }
            if (computerBoard[row][col] == 'X' || computerBoard[row][col] == 'O') {
                cout << "Already attacked this position! Try again." << endl;
                continue;
            }

            valid = true;
        }

        if (computerBoard[row][col] >= '1' && computerBoard[row][col] <= '5') {
            computerBoard[row][col] = 'X';
            LeftBoard[row][col] = 'X';
            MiddleBoard[row][col] = 'X';
            playerScore += 10;
            cout << " HIT!" << endl;
            
            checkAndSinkShip(computerBoard, computerShipSunk, computerTurns, "Computer");
        } else {
            computerBoard[row][col] = 'O';
            LeftBoard[row][col] = 'O';
            MiddleBoard[row][col] = 'O';
            playerScore -= 1;
            cout << " MISS!" << endl;
        }
    }
    
    cout << "=== SCORES AFTER PLAYER'S TURN ===" << endl;
    updateScore(playerScore);
}

void computerAttack(char playerBoard[10][10], int &computerScore) {
    int row, col;
    cout << "\nCOMPUTER'S TURN (Attacks: " << computerTurns << ")" << endl;
    cout << "Player Turns Remaining: " << playerTurns << endl;
    
    for (int i = 0; i < computerTurns; i++) {
        bool valid = false;
        while (!valid) {
            row = rand() % 10;
            col = rand() % 10;
            if (playerBoard[row][col] != 'X' && playerBoard[row][col] != 'O') {
                valid = true;
            }
        }

        cout << "Computer attack " << (i+1) << " at (" << row << ", " << col << ") - ";

        if (playerBoard[row][col] >= '1' && playerBoard[row][col] <= '5') {
            playerBoard[row][col] = 'X';
            RightBoard[row][col] = 'X';
            MiddleBoard[row][col] = 'X';
            computerScore += 10;
            cout << "HIT!" << endl;
            
            checkAndSinkShip(playerBoard, playerShipSunk, playerTurns, "Player");
        } else {
            playerBoard[row][col] = 'O';
            RightBoard[row][col] = 'O';
            MiddleBoard[row][col] = 'O';
            computerScore -= 1;
            cout << "MISS!" << endl;
        }
    }
    
    cout << "=== SCORES AFTER COMPUTER'S TURN ===" << endl;
    updateScore2(computerScore);
}

void player1Attack(char player2Board[10][10], int &player1Score) {
    int row, col;
    cout << "PLAYER 1 TURN (Attacks: " << playerTurns << ")" << endl;
    cout << "Player 2 Turns Remaining: " << computerTurns << endl;
    
    for (int i = 0; i < playerTurns; i++) {
        bool valid = false;
        while (!valid) {
            cout << "Attack " << (i+1) << " - Enter row col: ";
            cin >> row >> col;

            if (row < 0 || col < 0 || row > 9 || col > 9) {
                cout << "Invalid coordinates! Try again." << endl;
                continue;
            }
            if (player2Board[row][col] == 'X' || player2Board[row][col] == 'O') {
                cout << "Already attacked this position! Try again." << endl;
                continue;
            }

            valid = true;
        }

        if (player2Board[row][col] >= '1' && player2Board[row][col] <= '5') {
            player2Board[row][col] = 'X';
            LeftBoard[row][col] = 'X';
            MiddleBoard[row][col] = 'X';
            player1Score += 10;
            cout << " HIT!" << endl;
            
            checkAndSinkShip(player2Board, computerShipSunk, computerTurns, "Player 2");
        } else {
            player2Board[row][col] = 'O';
            LeftBoard[row][col] = 'O';
            MiddleBoard[row][col] = 'O';
            player1Score -= 1;
            cout << " MISS!" << endl;
        }
    }
    
    cout << "=== SCORES AFTER PLAYER 1'S TURN ===" << endl;
    updateScore(player1Score);
}

void player2Attack(char player1Board[10][10], int &player2Score) {
    int row, col;
    cout << "\nPLAYER 2 TURN (Attacks: " << computerTurns << ")" << endl;
    cout << "Player 1 Turns Remaining: " << playerTurns << endl;
    
    for (int i = 0; i < computerTurns; i++) {
        bool valid = false;
        while (!valid) {
            cout << "Attack " << (i+1) << " - Enter row col: ";
            cin >> row >> col;

            if (row < 0 || col < 0 || row > 9 || col > 9) {
                cout << "Invalid coordinates! Try again." << endl;
                continue;
            }
            if (player1Board[row][col] == 'X' || player1Board[row][col] == 'O') {
                cout << "Already attacked this position! Try again." << endl;
                continue;
            }

            valid = true;
        }

        if (player1Board[row][col] >= '1' && player1Board[row][col] <= '5') {
            player1Board[row][col] = 'X';
            RightBoard[row][col] = 'X';
            MiddleBoard[row][col] = 'X';
            player2Score += 10;
            cout << " HIT!" << endl;
            
            checkAndSinkShip(player1Board, playerShipSunk, playerTurns, "Player 1");
        } else {
            player1Board[row][col] = 'O';
            RightBoard[row][col] = 'O';
            MiddleBoard[row][col] = 'O';
            player2Score -= 1;
            cout << " MISS!" << endl;
        }
    }
    
    cout << "=== SCORES AFTER PLAYER 2'S TURN ===" << endl;
    updateScore2(player2Score);
}

void vsComputer(char playerBoard[10][10], char computerBoard[10][10]) {
    playerTurns = 6;
    computerTurns = 6;
    
    srand(time(0));
    clearScreen();
    int playerScore = 0;
    int computerScore = 0;
    
    for (int i = 0; i < 5; i++) {
        playerShipSunk[i] = false;
        computerShipSunk[i] = false;
    }
    
    initializeBoard(playerBoard);
    initializeBoard(computerBoard);
    initializeBoard(LeftBoard);
    initializeBoard(RightBoard);
    initializeBoard(MiddleBoard);
    printBoard(MiddleBoard, true);

    cout << "=== PLACE YOUR SHIPS ===\n";
    playerships(playerBoard);
    
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (playerBoard[i][j] >= '1' && playerBoard[i][j] <= '5') {
                RightBoard[i][j] = playerBoard[i][j];
                MiddleBoard[i][j] = playerBoard[i][j];
            }
        }
    }
    
    clearScreen();
    cout << "=== INITIAL SCORES ===" << endl;
    updateScore(playerScore);
    updateScore2(computerScore);
    printBoard(MiddleBoard, true);
    cout << "Press enter for computer ships...";
    cin.ignore();
    cin.get();
    
    initializeBoard(computerBoard);
    setRandomShips(computerBoard);
    
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (computerBoard[i][j] >= '1' && computerBoard[i][j] <= '5') {
                LeftBoard[i][j] = computerBoard[i][j];
            }
        }
    }
    
    initializeBoard(MiddleBoard);
    clearScreen();
    printBoard(MiddleBoard, true);
    cout << "Press Enter to start the game...";
    cin.get();
    
    while (true) {
        clearScreen();
        initializeBoard(MiddleBoard);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (LeftBoard[i][j] == 'X' || LeftBoard[i][j] == 'O') {
                    MiddleBoard[i][j] = LeftBoard[i][j];
                }
            }
        }
        
        printBoard(MiddleBoard, true);
        playerAttack(computerBoard, playerScore);
        
        if (computerTurns <= 2) {
            clearScreen();
            cout << "\n========================================\n";
            cout << "         GAME OVER - PLAYER WINS!       \n";
            cout << "========================================\n";
            cout << "Final Player Score: " << playerScore << endl;
            cout << "Final Computer Score: " << computerScore << endl;
            break;
        }
        
        clearScreen();
        initializeBoard(MiddleBoard);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (LeftBoard[i][j] == 'X' || LeftBoard[i][j] == 'O') {
                    MiddleBoard[i][j] = LeftBoard[i][j];
                }
            }
        }
        
        printBoard(MiddleBoard, true);
        cout << "\n=== CURRENT SCORES ===" << endl;
        updateScore(playerScore);
        updateScore2(computerScore);
        cout << "Press Enter for computer turn...";
        cin.get();
        
        clearScreen();
        initializeBoard(MiddleBoard);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (RightBoard[i][j] >= '1' && RightBoard[i][j] <= '5' || RightBoard[i][j] == 'X' || RightBoard[i][j] == 'O') {
                    MiddleBoard[i][j] = RightBoard[i][j];
                }
            }
        }
        
        printBoard(MiddleBoard, true);
        computerAttack(playerBoard, computerScore);
        
        if (playerTurns <= 0) {
            clearScreen();
            cout << "\n========================================\n";
            cout << "        GAME OVER - COMPUTER WINS!      \n";
            cout << "========================================\n";
            cout << "Final Player Score: " << playerScore << endl;
            cout << "Final Computer Score: " << computerScore << endl;
            break;
        }
        
        clearScreen();
        initializeBoard(MiddleBoard);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (RightBoard[i][j] >= '1' && RightBoard[i][j] <= '5' || RightBoard[i][j] == 'X' || RightBoard[i][j] == 'O') {
                    MiddleBoard[i][j] = RightBoard[i][j];
                }
            }
        }
        
        printBoard(MiddleBoard, true);
        cout << "=== CURRENT SCORES ===" << endl;
        updateScore(playerScore);
        updateScore2(computerScore);
        cout << "Press Enter for your turn...";
        cin.get();
    }
}

void vsPlayer(char player1Board[10][10], char player2Board[10][10]) {
    playerTurns = 6;
    computerTurns = 6;
    
    clearScreen();
    int player1Score = 0;
    int player2Score = 0;
    
    for (int i = 0; i < 5; i++) {
        playerShipSunk[i] = false;
        computerShipSunk[i] = false;
    }
    
    initializeBoard(player1Board);
    initializeBoard(player2Board);
    initializeBoard(LeftBoard);
    initializeBoard(RightBoard);
    initializeBoard(MiddleBoard);
    printBoard(MiddleBoard, true);

    cout << "=== PLAYER 1 PLACE YOUR SHIPS ===\n";
    playerships(player1Board);
    
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (player1Board[i][j] >= '1' && player1Board[i][j] <= '5') {
                RightBoard[i][j] = player1Board[i][j];
                MiddleBoard[i][j] = player1Board[i][j];
            }
        }
    }
    
    clearScreen();
    cout << "=== INITIAL SCORES ===" << endl;
    updateScore(player1Score);
    updateScore2(player2Score);
    printBoard(MiddleBoard, true);
    cout << "Press enter for Player 2 to place ships...";
    cin.ignore();
    cin.get();
    
    initializeBoard(LeftBoard);
    initializeBoard(MiddleBoard);
    clearScreen();
    printBoard(MiddleBoard, true);
    cout << "=== PLAYER 2 PLACE YOUR SHIPS ===\n";
    playerships(player2Board);
    
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (player2Board[i][j] >= '1' && player2Board[i][j] <= '5') {
                LeftBoard[i][j] = player2Board[i][j];
            }
        }
    }
    
    initializeBoard(MiddleBoard);
    clearScreen();
    printBoard(MiddleBoard, true);
    cout << "Press Enter to start the game...";
    cin.get();
    
    while (true) {
        clearScreen();
        initializeBoard(MiddleBoard);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (LeftBoard[i][j] == 'X' || LeftBoard[i][j] == 'O') {
                    MiddleBoard[i][j] = LeftBoard[i][j];
                }
            }
        }
        
        printBoard(MiddleBoard, true);
        player1Attack(player2Board, player1Score);
        
        if (computerTurns <= 2) {
            clearScreen();
            cout << "\n========================================\n";
            cout << "         GAME OVER - PLAYER 1 WINS!     \n";
            cout << "========================================\n";
            cout << "Final Player 1 Score: " << player1Score << endl;
            cout << "Final Player 2 Score: " << player2Score << endl;
            break;
        }
        
        clearScreen();
        initializeBoard(MiddleBoard);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (LeftBoard[i][j] == 'X' || LeftBoard[i][j] == 'O') {
                    MiddleBoard[i][j] = LeftBoard[i][j];
                }
            }
        }
        
        printBoard(MiddleBoard, true);
        cout << "\n=== CURRENT SCORES ===" << endl;
        updateScore(player1Score);
        updateScore2(player2Score);
        cout << "Press Enter for Player 2 turn...";
        cin.get();
        
        clearScreen();
        initializeBoard(MiddleBoard);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (RightBoard[i][j] >= '1' && RightBoard[i][j] <= '5' || RightBoard[i][j] == 'X' || RightBoard[i][j] == 'O') {
                    MiddleBoard[i][j] = RightBoard[i][j];
                }
            }
        }
        
        printBoard(MiddleBoard, true);
        player2Attack(player1Board, player2Score);
        
        if (playerTurns <= 0) {
            clearScreen();
            cout << "\n========================================\n";
            cout << "        GAME OVER - PLAYER 2 WINS!      \n";
            cout << "========================================\n";
            cout << "Final Player 1 Score: " << player1Score << endl;
            cout << "Final Player 2 Score: " << player2Score << endl;
            break;
        }
        
        clearScreen();
        initializeBoard(MiddleBoard);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (RightBoard[i][j] >= '1' && RightBoard[i][j] <= '5' || RightBoard[i][j] == 'X' || RightBoard[i][j] == 'O') {
                    MiddleBoard[i][j] = RightBoard[i][j];
                }
            }
        }
        
        printBoard(MiddleBoard, true);
        cout << "=== CURRENT SCORES ===" << endl;
        updateScore(player1Score);
        updateScore2(player2Score);
        cout << "Press Enter for Player 1 turn...";
        cin.get();
    }
}

void loadLeaderboard(string playerNames[], int playerScores[], int &totalPlayers) {
    ifstream file("leaderboard.txt");
    totalPlayers = 0;
    
    if (file.is_open()) {
        string name;
        int score;
        
        while (file >> name >> score && totalPlayers < 100) {
            playerNames[totalPlayers] = name;
            playerScores[totalPlayers] = score;
            totalPlayers++;
        }
        file.close();
    }
}

void sortLeaderboard(string playerNames[], int playerScores[], int totalPlayers) {
    for (int i = 0; i < totalPlayers - 1; i++) {
        for (int j = 0; j < totalPlayers - i - 1; j++) {
            if (playerScores[j] < playerScores[j + 1]) {
                int tempScore = playerScores[j];
                playerScores[j] = playerScores[j + 1];
                playerScores[j + 1] = tempScore;
                
                string tempName = playerNames[j];
                playerNames[j] = playerNames[j + 1];
                playerNames[j + 1] = tempName;
            }
        }
    }
}

void showLeaderBoard(const string playerNames[], const int playerScores[], int totalPlayers) {
    clearScreen();
    
    cout << endl;
    cout << "\t\tLEADERBOARD" << endl;
    cout << endl << endl;
    
    if (totalPlayers == 0) {
        cout << "No scores recorded yet!" << endl;
    } else {
        cout << "Rank\tPlayer Name\t\tScore" << endl;
        cout << endl;
        
        int displayCount = (totalPlayers < 10) ? totalPlayers : 10;
        for (int i = 0; i < displayCount; i++) {
            cout << (i + 1) << "\t" << playerNames[i] << "\t\t\t" << playerScores[i] << endl;
        }
    }
    
    cout << endl;
    cout << "(Press any key to return to menu...)" << endl;
    _getch();
}

void saveScore(const string &playerName, int score) {
    ofstream file("leaderboard.txt", ios::app);
    if (file.is_open()) {
        file << playerName << " " << score << endl;
        file.close();
    } else {
        cout << "Error: Unable to save score!" << endl;
    }
}
void showMenu() {
    char computerBoard[10][10];
    char playerBoard[10][10];
    char player1Board[10][10];
    char player2Board[10][10];
    
    string playerNames[100];
    int playerScores[100];
    int totalPlayers = 0;
    string currentPlayerName; // You need to declare this
    
    while (true) {  // Add a loop to keep showing the menu
        clearScreen();
        cout << endl;
        cout << "----------------------------" << endl << endl;
        cout << "WELCOME TO BATTLESHIP GAME" << endl;
        cout << endl ;
        cout << "----------------------------" << endl;
        cout << "\t\tMAIN MENU" << endl;
        cout << endl << endl;
        
        cout << "1.  Start New Game" << endl;
        cout << "2.  Instructions" << endl;
        cout << "3.  View Leaderboard" << endl;
        cout << "4.  Exit" << endl << endl;
        cout << endl << endl;
        
        int choice;
        cout << "Enter your choice (1-4): ";
        cin >> choice;
        
        if (choice == 1) {
            clearScreen();

            cout << endl;
            cout << "\t\tSTART NEW GAME" << endl;
  
            cout << endl << endl;
            
            cout << "Enter Player Name: ";
            cin >> currentPlayerName;
            
            int gameMode;
            cout << "\n1. Play vs Computer\n";
            cout << "2. Play vs Player\n";
            cout << "Enter your choice (1 or 2): ";
            cin >> gameMode;
            
            if (gameMode == 1) {
                vsComputer(playerBoard, computerBoard);
            } else if (gameMode == 2) {
                vsPlayer(player1Board, player2Board);
            }
        } else if (choice == 2) {
            clearScreen();
            cout << endl;
            cout << "\t\tINSTRUCTIONS" << endl;
            cout << endl << endl;
            cout << "1. Place your ships on the grid" << endl;
            cout << "2. Ships: Carrier(5), Battleship(4), Cruiser(3), Submarine(3), Destroyer(2)" << endl;
            cout << "3. Take turns attacking enemy coordinates" << endl;
            cout << "4. Hit all enemy ships to win" << endl;
            cout << "5. When a ship sinks, opponent loses 1 turn" << endl;
            cout << endl;
            cout << endl;
            cout << "(Press any key to return to menu...)" << endl;
            _getch();
        } else if (choice == 3) {
            loadLeaderboard(playerNames, playerScores, totalPlayers);
            sortLeaderboard(playerNames, playerScores, totalPlayers);
            showLeaderBoard(playerNames, playerScores, totalPlayers);
        } else if (choice == 4) {
            cout << "Thanks for playing! Goodbye!" << endl;
            break;  // Now this break works correctly
        } else {
            cout << "Invalid choice! Press any key to try again..." << endl;
            _getch();
        }
    }  // End of while loop
}  // End of function

int main() {
    showMenu();
    return 0;
}
