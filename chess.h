#ifndef CHESS_H
#define CHESS_H

#include <windows.h>

#define BOARD_SIZE 8
#define WHITE_TIME 600
#define BLACK_TIME 600

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int selectedRow;
    int selectedCol;
    int validMoves[64]; // Store as (row * 8 + col)
    int validMoveCount;
    int currentTurn; // 0 = white, 1 = black
    int gameOver;
    int whiteTime;
    int blackTime;
    int gameMode; // 1 = robot, 2 = friend
    int whiteCaptured[16];
    int blackCaptured[16];
    int whiteCapturedCount;
    int blackCapturedCount;
} ChessGameState;

LRESULT CALLBACK ChessWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void ShowChessGame(HWND parentHwnd, int gameMode);
void DrawChessBoard(HDC hdc, ChessGameState *state, HWND hwnd);
void HandleSquareClick(ChessGameState *state, int row, int col);
void GetValidMoves(ChessGameState *state, int row, int col);
void MovePiece(ChessGameState *state, int fromRow, int fromCol, int toRow, int toCol);
void RobotMove(ChessGameState *state);
int IsCheckmate(ChessGameState *state);
void FindKing(ChessGameState *state, int *row, int *col, int color);
int IsInCheck(ChessGameState *state, int row, int col, int color);
void StartTimer(ChessGameState *state, HWND hwnd);
void UpdateTimerDisplay(ChessGameState *state, HWND hwnd);
void ResetGame(ChessGameState *state);

#endif