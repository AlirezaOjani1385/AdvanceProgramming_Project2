#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int ASCII_A = 65;
const int ASCII_ONE = 49;
const int ROW_COUNT = 7;
const int COL_COUNT = 7;
const int POSSIBLE_MOVES = 4;
const int rowDelta[POSSIBLE_MOVES] = {2, -2, 0, 0};
const int colDelta[POSSIBLE_MOVES] = {0, 0, 2 ,-2};
const string LOSER = "Loser";
const char PLAYER = 'N';
const char GROUND = 'O';
const char SPACE = ' ';
const string MOVE_NAMES[POSSIBLE_MOVES] = {"RIGHT", "LEFT", "DOWN", "UP"};

typedef struct Move {
    int row, col;
    int jumpRow, jumpCol;
    int newRow, newCol;
} Move;

void getBoard(char board[ROW_COUNT][COL_COUNT]);
bool arePlayersWin(char board[ROW_COUNT][COL_COUNT]);
bool isValidPlace(char board[ROW_COUNT][COL_COUNT], Move move);
void updateBoard(char board[ROW_COUNT][COL_COUNT], Move move);
void undoBoard(char board[ROW_COUNT][COL_COUNT], Move move);
vector<Move> findAllMoves(char board[ROW_COUNT][COL_COUNT]);
bool solve(char board[ROW_COUNT][COL_COUNT], vector<Move>& rightMoves);
string direction(int row, int col, int newRow, int newCol);
string convertMovesToStrings(int row, int col);
void printWay(vector<Move> rightMoves);

int main() {
    char board[ROW_COUNT][COL_COUNT];
    vector<Move> rightMoves;
    getBoard(board);
    if (solve(board, rightMoves)) {
        printWay(rightMoves);
    }
    else {
        cout << LOSER << endl;
    }
}

void getBoard(char board[ROW_COUNT][COL_COUNT]) {
    for (int rowIndex=0; rowIndex<ROW_COUNT; rowIndex++) {
        string lineOfBoard;
        cin >> lineOfBoard;
        for (int colIndex=0; colIndex<COL_COUNT; colIndex++) {
            board[rowIndex][colIndex] = lineOfBoard[colIndex];
        }
    }
}

bool arePlayersWin(char board[ROW_COUNT][COL_COUNT]) {
    int playerCount = 0;
    int playerRow = -1;
    int playerCol = -1;
    for (int rowIndex=0; rowIndex<ROW_COUNT; rowIndex++) {
        for (int colIndex=0; colIndex<COL_COUNT; colIndex++) {
            if (board[rowIndex][colIndex] == PLAYER) {
                playerRow = rowIndex;
                playerCol = colIndex;
                playerCount++;
            }
        }
    }
    return (playerCol == 3 && playerRow == 3 && playerCount == 1);
}

bool isValidPlace(char board[ROW_COUNT][COL_COUNT], Move move) {
    if ((move.newRow < 0) || (move.newRow >= ROW_COUNT) || (move.newCol < 0) || (move.newCol >= COL_COUNT) || 
        (move.jumpRow < 0) || (move.jumpRow >= ROW_COUNT) || (move.jumpCol < 0) || (move.jumpCol >= COL_COUNT)) {
        return false;
    }
    if (board[move.jumpRow][move.jumpCol] != PLAYER || board[move.newRow][move.newCol] != GROUND) {
        return false;
    }
    return true;
}

void updateBoard(char board[ROW_COUNT][COL_COUNT], Move move) {
    board[move.row][move.col] = GROUND;
    board[move.jumpRow][move.jumpCol] = GROUND;
    board[move.newRow][move.newCol] = PLAYER;
}

void undoBoard(char board[ROW_COUNT][COL_COUNT], Move move) {
    board[move.row][move.col] = PLAYER;
    board[move.jumpRow][move.jumpCol] = PLAYER;
    board[move.newRow][move.newCol] = GROUND;
}

vector<Move> findAllMoves(char board[ROW_COUNT][COL_COUNT]) {
    vector<Move> allMoves;
    for (int rowIndex=0; rowIndex<ROW_COUNT; rowIndex++) {
        for (int colIndex=0; colIndex<COL_COUNT; colIndex++) {
            if (board[rowIndex][colIndex] == PLAYER) {
                for (int move=0; move<POSSIBLE_MOVES; move++) {
                    int newRow = rowIndex + rowDelta[move];
                    int newCol = colIndex + colDelta[move]; 
                    int jumpRow = (rowIndex + newRow) / 2;
                    int jumpCol = (colIndex + newCol) / 2;
                    Move oneMove = {rowIndex, colIndex, jumpRow, jumpCol, newRow, newCol};
                    allMoves.push_back(oneMove);
                }
            }
        }
    }
    return allMoves;
}

bool solve(char board[ROW_COUNT][COL_COUNT], vector<Move>& rightMoves) {
    if (arePlayersWin(board)) {
        return true;
    }
    vector<Move> allMoves = findAllMoves(board);
    for (Move move : allMoves) {
        if (!isValidPlace(board, move)) {
            continue;
        }
        updateBoard(board, move);
        rightMoves.push_back(move);
        if (solve(board, rightMoves)) {
            return true;
        }
        undoBoard(board, move);
        rightMoves.pop_back();
    }
    return false;
}

string direction(int row, int col, int newRow, int newCol) {
    if (row == newRow && newCol > col) {
        return MOVE_NAMES[0];
    }
    else if (row == newRow && newCol < col) {
        return MOVE_NAMES[1];
    }
    else if (col == newCol && newRow > row) {
        return MOVE_NAMES[2];
    }
    else {
        return MOVE_NAMES[3];
    }
}

string convertMovesToStrings(int row, int col) {
    string square = "";
    square += (char)(row + ASCII_A);
    square += (char)(col + ASCII_ONE);
    return square;
}

void printWay(vector<Move> rightMoves) {
    for (Move move : rightMoves) {
        cout << convertMovesToStrings(move.row, move.col) << SPACE << direction(move.row, move.col, move.newRow, move.newCol) << endl;
    }
}