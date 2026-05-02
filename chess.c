#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "chess.h"

// Global state for the chess window
static ChessGameState g_gameState;
static HWND g_chessHwnd = NULL;
static HWND g_whiteTimerLabel = NULL;
static HWND g_blackTimerLabel = NULL;
static HWND g_turnLabel = NULL;
static HWND g_whiteCapturesLabel = NULL;
static HWND g_blackCapturesLabel = NULL;
static HWND g_newGameBtn = NULL;
static HWND g_menuBtn = NULL;
static HWND g_drawBtn = NULL;
static HWND g_resignBtn = NULL;
static HWND g_boardCanvas = NULL;
static int g_boardSize = 0;
static int g_boardOffsetX = 0;
static int g_boardOffsetY = 0;
static int g_timerId = 0;

// Piece symbols
static const wchar_t* PIECES[] = {
    L"♔", L"♕", L"♖", L"♗", L"♘", L"♙",  // White: K, Q, R, B, N, P
    L"♚", L"♛", L"♜", L"♝", L"♞", L"♟"   // Black: k, q, r, b, n, p
};

LRESULT CALLBACK ChessWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            g_chessHwnd = hwnd;
            CreateChessWindow(hwnd);
            break;
            
        case WM_COMMAND:
            if ((HWND)lParam == g_newGameBtn) {
                ResetGame(&g_gameState);
                InvalidateRect(g_boardCanvas, NULL, TRUE);
                UpdateWindow(hwnd);
            } else if ((HWND)lParam == g_menuBtn) {
                if (g_timerId) {
                    KillTimer(hwnd, g_timerId);
                    g_timerId = 0;
                }
                DestroyWindow(hwnd);
            } else if ((HWND)lParam == g_drawBtn) {
                if (MessageBox(hwnd, L"Do you want to offer a draw?", L"Draw", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                    g_gameState.gameOver = 1;
                    MessageBox(hwnd, L"Game ended in a draw!", L"Game Over", MB_OK);
                }
            } else if ((HWND)lParam == g_resignBtn) {
                if (MessageBox(hwnd, L"Are you sure you want to resign?", L"Resign", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                    g_gameState.gameOver = 1;
                    wchar_t msg[100];
                    swprintf(msg, 100, L"%s wins!", g_gameState.currentTurn == 0 ? L"White" : L"Black");
                    MessageBox(hwnd, msg, L"Game Over", MB_OK);
                }
            }
            break;
            
        case WM_LBUTTONDOWN: {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            
            // Check if click is on board
            if (x >= g_boardOffsetX && x < g_boardOffsetX + g_boardSize &&
                y >= g_boardOffsetY && y < g_boardOffsetY + g_boardSize) {
                int col = (x - g_boardOffsetX) / (g_boardSize / 8);
                int row = (y - g_boardOffsetY) / (g_boardSize / 8);
                
                if (row >= 0 && row < 8 && col >= 0 && col < 8) {
                    HandleSquareClick(&g_gameState, row, col);
                    InvalidateRect(g_boardCanvas, NULL, TRUE);
                    UpdateWindow(hwnd);
                    
                    // Robot move
                    if (g_gameState.gameMode == 1 && !g_gameState.gameOver && g_gameState.currentTurn == 1) {
                        Sleep(500);
                        RobotMove(&g_gameState);
                        InvalidateRect(g_boardCanvas, NULL, TRUE);
                        UpdateWindow(hwnd);
                    }
                }
            }
            break;
        }
            
        case WM_TIMER:
            UpdateTimerDisplay(&g_gameState, g_chessHwnd);
            break;
            
        case WM_DESTROY:
            if (g_timerId) {
                KillTimer(hwnd, g_timerId);
                g_timerId = 0;
            }
            break;
            
        case WM_SIZE: {
            int width = LOWORD(lParam);
            int height = HIWORD(lParam);
            // Resize canvas
            if (g_boardCanvas) {
                MoveWindow(g_boardCanvas, 300, 50, width - 400, height - 100, TRUE);
            }
            break;
        }
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void ShowChessGame(HWND parentHwnd, int gameMode) {
    HINSTANCE hInstance = (HINSTANCE)GetWindowLong(parentHwnd, GWL_HINSTANCE);
    
    WNDCLASS wc = {0};
    wc.lpfnWndProc = ChessWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "ChessGameClass";
    wc.hbrBackground = CreateSolidBrush(RGB(26, 26, 46));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    RegisterClass(&wc);
    
    HWND hwnd = CreateWindow(
        "ChessGameClass",
        gameMode == 1 ? L"Chess Game - vs Robot" : L"Chess Game - vs Friend",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1000, 700,
        NULL, NULL, hInstance, NULL
    );
    
    // Initialize game state
    memset(&g_gameState, 0, sizeof(ChessGameState));
    g_gameState.gameMode = gameMode;
    g_gameState.whiteTime = WHITE_TIME;
    g_gameState.blackTime = BLACK_TIME;
    g_gameState.currentTurn = 0;
    g_gameState.selectedRow = -1;
    g_gameState.selectedCol = -1;
    
    // Initialize board
    const char initialBoard[8][8] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(g_gameState.board, initialBoard, sizeof(initialBoard));
    
    ShowWindow(hwnd, SW_SHOW);
}

void CreateChessWindow(HWND hwnd) {
    // Left panel - Player info
    HWND leftPanel = CreateWindow(
        "STATIC", NULL,
        WS_VISIBLE | WS_CHILD,
        10, 50, 120, 600,
        hwnd, NULL, NULL, NULL
    );
    
    // White player info
    HWND whiteFrame = CreateWindow(
        "STATIC", NULL,
        WS_VISIBLE | WS_CHILD,
        20, 60, 130, 100,
        hwnd, NULL, NULL, NULL
    );
    
    HWND whiteLabel = CreateWindow(
        "STATIC",
        L"♔ White",
        WS_VISIBLE | WS_CHILD,
        30, 70, 100, 25,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(whiteLabel, WM_SETFONT, (WPARAM)CreateFont(16, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    g_whiteTimerLabel = CreateWindow(
        "STATIC",
        L"10:00",
        WS_VISIBLE | WS_CHILD,
        30, 100, 100, 35,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_whiteTimerLabel, WM_SETFONT, (WPARAM)CreateFont(28, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Courier", 0), 0);
    
    // Black player info
    HWND blackLabel = CreateWindow(
        "STATIC",
        L"♚ Black",
        WS_VISIBLE | WS_CHILD,
        30, 160, 100, 25,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(blackLabel, WM_SETFONT, (WPARAM)CreateFont(16, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    g_blackTimerLabel = CreateWindow(
        "STATIC",
        L"10:00",
        WS_VISIBLE | WS_CHILD,
        30, 190, 100, 35,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_blackTimerLabel, WM_SETFONT, (WPARAM)CreateFont(28, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Courier", 0), 0);
    
    // Board canvas
    RECT clientRect;
    GetClientRect(hwnd, &clientRect);
    int boardWidth = clientRect.right - 400;
    int boardHeight = clientRect.bottom - 100;
    
    g_boardCanvas = CreateWindow(
        "STATIC", NULL,
        WS_VISIBLE | WS_CHILD | SS_BITMAP,
        150, 50, boardWidth, boardHeight,
        hwnd, NULL, NULL, NULL
    );
    
    // Right panel - Controls
    g_turnLabel = CreateWindow(
        "STATIC",
        L"White's Turn",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        820, 60, 150, 30,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_turnLabel, WM_SETFONT, (WPARAM)CreateFont(16, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    g_newGameBtn = CreateWindow(
        "BUTTON",
        L"🔄 New Game",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        820, 110, 130, 35,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_newGameBtn, WM_SETFONT, (WPARAM)CreateFont(14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    g_menuBtn = CreateWindow(
        "BUTTON",
        L"🏠 Menu",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        820, 155, 130, 35,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_menuBtn, WM_SETFONT, (WPARAM)CreateFont(14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    g_drawBtn = CreateWindow(
        "BUTTON",
        L"🤝 Offer Draw",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        820, 200, 130, 35,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_drawBtn, WM_SETFONT, (WPARAM)CreateFont(14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    g_resignBtn = CreateWindow(
        "BUTTON",
        L"🏳️ Resign",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        820, 245, 130, 35,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_resignBtn, WM_SETFONT, (WPARAM)CreateFont(14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    // Captured pieces
    HWND captureLabel = CreateWindow(
        "STATIC",
        L"Captured Pieces",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        820, 310, 130, 25,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(captureLabel, WM_SETFONT, (WPARAM)CreateFont(12, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    g_whiteCapturesLabel = CreateWindow(
        "STATIC",
        L"",
        WS_VISIBLE | WS_CHILD,
        820, 340, 130, 80,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_whiteCapturesLabel, WM_SETFONT, (WPARAM)CreateFont(14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    g_blackCapturesLabel = CreateWindow(
        "STATIC",
        L"",
        WS_VISIBLE | WS_CHILD,
        820, 420, 130, 80,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_blackCapturesLabel, WM_SETFONT, (WPARAM)CreateFont(14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    // Start timer
    g_timerId = SetTimer(hwnd, 1, 1000, NULL);
}

void DrawChessBoard(HDC hdc, ChessGameState *state, HWND hwnd) {
    RECT rect;
    GetClientRect(hwnd, &rect);
    
    int width = rect.right - 400;
    int height = rect.bottom - 100;
    
    g_boardSize = min(width, height);
    g_boardSize = (g_boardSize / 8) * 8; // Ensure multiple of 8
    
    g_boardOffsetX = 150 + (width - g_boardSize) / 2;
    g_boardOffsetY = 50 + (height - g_boardSize) / 2;
    
    int squareSize = g_boardSize / 8;
    
    // Draw squares
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int x1 = g_boardOffsetX + col * squareSize;
            int y1 = g_boardOffsetY + row * squareSize;
            int x2 = x1 + squareSize;
            int y2 = y1 + squareSize;
            
            // Alternate colors
            COLORREF color;
            if ((row + col) % 2 == 0) {
                color = RGB(245, 222, 179); // Light square
            } else {
                color = RGB(139, 69, 19);   // Dark square
            }
            
            // Highlight selected square
            if (state->selectedRow == row && state->selectedCol == col) {
                color = RGB(247, 220, 111);
            }
            
            // Highlight valid moves
            int isValidMove = 0;
            for (int i = 0; i < state->validMoveCount; i++) {
                int moveRow = state->validMoves[i] / 8;
                int moveCol = state->validMoves[i] % 8;
                if (moveRow == row && moveCol == col) {
                    isValidMove = 1;
                    break;
                }
            }
            if (isValidMove) {
                color = RGB(130, 224, 170);
            }
            
            HBRUSH brush = CreateSolidBrush(color);
            SelectObject(hdc, brush);
            Rectangle(hdc, x1, y1, x2, y2);
            DeleteObject(brush);
        }
    }
    
    // Draw pieces
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            char piece = state->board[row][col];
            if (piece != ' ') {
                int x = g_boardOffsetX + col * squareSize + squareSize / 2;
                int y = g_boardOffsetY + row * squareSize + squareSize / 2;
                
                // Get piece symbol
                wchar_t symbol[10] = L"";
                int pieceIndex = -1;
                
                switch (piece) {
                    case 'K': pieceIndex = 0; break;
                    case 'Q': pieceIndex = 1; break;
                    case 'R': pieceIndex = 2; break;
                    case 'B': pieceIndex = 3; break;
                    case 'N': pieceIndex = 4; break;
                    case 'P': pieceIndex = 5; break;
                    case 'k': pieceIndex = 6; break;
                    case 'q': pieceIndex = 7; break;
                    case 'r': pieceIndex = 8; break;
                    case 'b': pieceIndex = 9; break;
                    case 'n': pieceIndex = 10; break;
                    case 'p': pieceIndex = 11; break;
                }
                
                if (pieceIndex >= 0) {
                    // Set color
                    COLORREF pieceColor = piece >= 'a' ? RGB(0, 0, 0) : RGB(255, 255, 255);
                    SetTextColor(hdc, pieceColor);
                    SetBkMode(hdc, TRANSPARENT);
                    
                    // Draw piece
                    HFONT font = CreateFont(squareSize * 0.7, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, L"Arial");
                    SelectObject(hdc, font);
                    DrawText(hdc, PIECES[pieceIndex], -1, &(RECT){x - squareSize/2, y - squareSize/2, x + squareSize/2, y + squareSize/2}, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    DeleteObject(font);
                }
            }
        }
    }
    
    // Draw column labels
    const char* cols = "abcdefgh";
    for (int i = 0; i < 8; i++) {
        int x = g_boardOffsetX + i * squareSize + squareSize / 2;
        int y = g_boardOffsetY + g_boardSize + 15;
        wchar_t label[2] = {cols[i], 0};
        SetTextColor(hdc, RGB(236, 240, 241));
        HFONT font = CreateFont(12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, L"Arial");
        SelectObject(hdc, font);
        DrawText(hdc, label, -1, &(RECT){x - 10, y, x + 10, y + 20}, DT_CENTER);
        DeleteObject(font);
    }
    
    // Draw row labels
    for (int i = 0; i < 8; i++) {
        int x = g_boardOffsetX - 15;
        int y = g_boardOffsetY + i * squareSize + squareSize / 2;
        wchar_t label[2] = {'8' - i, 0};
        SetTextColor(hdc, RGB(236, 240, 241));
        HFONT font = CreateFont(12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, L"Arial");
        SelectObject(hdc, font);
        DrawText(hdc, label, -1, &(RECT){x - 10, y - 10, x + 10, y + 10}, DT_CENTER);
        DeleteObject(font);
    }
}

void HandleSquareClick(ChessGameState *state, int row, int col) {
    if (state->gameOver) return;
    
    char piece = state->board[row][col];
    int isWhiteTurn = state->currentTurn == 0;
    int isOwnPiece = (piece >= 'A' && piece <= 'Z' && isWhiteTurn) || (piece >= 'a' && piece <= 'z' && !isWhiteTurn);
    
    if (state->selectedRow < 0) {
        // Selecting a piece
        if (piece != ' ' && isOwnPiece) {
            state->selectedRow = row;
            state->selectedCol = col;
            GetValidMoves(state, row, col);
        }
    } else {
        // Check if clicking on valid move
        int isValid = 0;
        for (int i = 0; i < state->validMoveCount; i++) {
            int moveRow = state->validMoves[i] / 8;
            int moveCol = state->validMoves[i] % 8;
            if (moveRow == row && moveCol == col) {
                isValid = 1;
                break;
            }
        }
        
        if (isValid) {
            MovePiece(state, state->selectedRow, state->selectedCol, row, col);
            state->selectedRow = -1;
            state->selectedCol = -1;
            state->validMoveCount = 0;
        } else if (piece != ' ' && isOwnPiece) {
            // Clicking on own piece - select it
            state->selectedRow = row;
            state->selectedCol = col;
            GetValidMoves(state, row, col);
        } else {
            // Deselect
            state->selectedRow = -1;
            state->selectedCol = -1;
            state->validMoveCount = 0;
        }
    }
}

void GetValidMoves(ChessGameState *state, int row, int col) {
    state->validMoveCount = 0;
    char piece = state->board[row][col];
    char pieceType = piece >= 'a' ? piece + 32 - 'a' + 'a' : piece + 32; // to lowercase
    
    // Simple piece type detection
    if (piece >= 'A' && piece <= 'Z') pieceType = piece + 32;
    else pieceType = piece;
    
    if (pieceType == 'p') { // Pawn
        int direction = (piece >= 'A' && piece <= 'Z') ? -1 : 1;
        int startRow = (piece >= 'A' && piece <= 'Z') ? 6 : 1;
        
        // Forward move
        int newRow = row + direction;
        if (newRow >= 0 && newRow < 8 && state->board[newRow][col] == ' ') {
            state->validMoves[state->validMoveCount++] = newRow * 8 + col;
            
            // Double move from start
            if (row == startRow) {
                newRow = row + 2 * direction;
                if (newRow >= 0 && newRow < 8 && state->board[newRow][col] == ' ') {
                    state->validMoves[state->validMoveCount++] = newRow * 8 + col;
                }
            }
        }
        
        // Captures
        for (int dc = -1; dc <= 1; dc += 2) {
            int newCol = col + dc;
            newRow = row + direction;
            if (newCol >= 0 && newCol < 8 && newRow >= 0 && newRow < 8) {
                char target = state->board[newRow][newCol];
                if (target != ' ') {
                    int isEnemy = (piece >= 'A' && piece <= 'Z' && target >= 'a' && target <= 'z') ||
                                  (piece >= 'a' && piece <= 'z' && target >= 'A' && target <= 'Z');
                    if (isEnemy) {
                        state->validMoves[state->validMoveCount++] = newRow * 8 + newCol;
                    }
                }
            }
        }
    } else if (pieceType == 'r') { // Rook
        GetStraightMoves(state, row, col, piece);
    } else if (pieceType == 'n') { // Knight
        int knightMoves[] = {-17, -15, -10, -6, 6, 10, 15, 17};
        for (int i = 0; i < 8; i++) {
            int newPos = row * 8 + col + knightMoves[i];
            int newRow = newPos / 8;
            int newCol = newPos % 8;
            if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                char target = state->board[newRow][newCol];
                if (target == ' ') {
                    state->validMoves[state->validMoveCount++] = newPos;
                } else {
                    int isEnemy = (piece >= 'A' && piece <= 'Z' && target >= 'a' && target <= 'z') ||
                                  (piece >= 'a' && piece <= 'z' && target >= 'A' && target <= 'Z');
                    if (isEnemy) {
                        state->validMoves[state->validMoveCount++] = newPos;
                    }
                }
            }
        }
    } else if (pieceType == 'b') { // Bishop
        GetDiagonalMoves(state, row, col, piece);
    } else if (pieceType == 'q') { // Queen
        GetStraightMoves(state, row, col, piece);
        GetDiagonalMoves(state, row, col, piece);
    } else if (pieceType == 'k') { // King
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                if (dr == 0 && dc == 0) continue;
                int newRow = row + dr;
                int newCol = col + dc;
                if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                    char target = state->board[newRow][newCol];
                    if (target == ' ') {
                        state->validMoves[state->validMoveCount++] = newRow * 8 + newCol;
                    } else {
                        int isEnemy = (piece >= 'A' && piece <= 'Z' && target >= 'a' && target <= 'z') ||
                                      (piece >= 'a' && piece <= 'z' && target >= 'A' && target <= 'Z');
                        if (isEnemy) {
                            state->validMoves[state->validMoveCount++] = newRow * 8 + newCol;
                        }
                    }
                }
            }
        }
    }
}

void GetStraightMoves(ChessGameState *state, int row, int col, char piece) {
    int directions[] = {-8, 8, -1, 1};
    
    for (int d = 0; d < 4; d++) {
        int delta = directions[d];
        for (int i = 1; i < 8; i++) {
            int newPos = row * 8 + col + delta * i;
            int newRow = newPos / 8;
            int newCol = newPos % 8;
            
            // Check bounds
            if (newRow < 0 || newRow >= 8 || newCol < 0 || newCol >= 8) break;
            if (d == 2 && newCol <= col - i) break; // Left
            if (d == 3 && newCol >= col + i) break; // Right
            
            char target = state->board[newRow][newCol];
            if (target == ' ') {
                state->validMoves[state->validMoveCount++] = newPos;
            } else {
                int isEnemy = (piece >= 'A' && piece <= 'Z' && target >= 'a' && target <= 'z') ||
                              (piece >= 'a' && piece <= 'z' && target >= 'A' && target <= 'Z');
                if (isEnemy) {
                    state->validMoves[state->validMoveCount++] = newPos;
                }
                break;
            }
        }
    }
}

void GetDiagonalMoves(ChessGameState *state, int row, int col, char piece) {
    int directions[] = {-9, -7, 7, 9};
    
    for (int d = 0; d < 4; d++) {
        int delta = directions[d];
        for (int i = 1; i < 8; i++) {
            int newPos = row * 8 + col + delta * i;
            int newRow = newPos / 8;
            int newCol = newPos % 8;
            
            // Check bounds
            if (newRow < 0 || newRow >= 8 || newCol < 0 || newCol >= 8) break;
            
            char target = state->board[newRow][newCol];
            if (target == ' ') {
                state->validMoves[state->validMoveCount++] = newPos;
            } else {
                int isEnemy = (piece >= 'A' && piece <= 'Z' && target >= 'a' && target <= 'z') ||
                              (piece >= 'a' && piece <= 'z' && target >= 'A' && target <= 'Z');
                if (isEnemy) {
                    state->validMoves[state->validMoveCount++] = newPos;
                }
                break;
            }
        }
    }
}

void MovePiece(ChessGameState *state, int fromRow, int fromCol, int toRow, int toCol) {
    char piece = state->board[fromRow][fromCol];
    char captured = state->board[toRow][toCol];
    
    // Track captures
    if (captured >= 'A' && captured <= 'Z') {
        state->whiteCaptured[state->whiteCapturedCount++] = captured;
    } else if (captured >= 'a' && captured <= 'z') {
        state->blackCaptured[state->blackCapturedCount++] = captured;
    }
    
    // Move piece
    state->board[toRow][toCol] = piece;
    state->board[fromRow][fromCol] = ' ';
    
    // Pawn promotion
    if ((piece >= 'A' && piece <= 'Z' && toRow == 0) || (piece >= 'a' && piece <= 'z' && toRow == 7)) {
        if (piece == 'P' || piece == 'p') {
            state->board[toRow][toCol] = piece == 'P' ? 'Q' : 'q';
        }
    }
    
    // Switch turn
    state->currentTurn = 1 - state->currentTurn;
    
    // Update turn label
    if (g_turnLabel) {
        wchar_t turnText[50];
        swprintf(turnText, 50, L"%s's Turn", state->currentTurn == 0 ? L"White" : L"Black");
        SetWindowText(g_turnLabel, turnText);
    }
    
    // Update captures display
    UpdateCapturesDisplay(state);
    
    // Check for checkmate
    if (IsCheckmate(state)) {
        state->gameOver = 1;
        wchar_t msg[100];
        swprintf(msg, 100, L"Checkmate! %s wins!", state->currentTurn == 1 ? L"White" : L"Black");
        MessageBox(g_chessHwnd, msg, L"Game Over", MB_OK);
    }
}

void UpdateCapturesDisplay(ChessGameState *state) {
    wchar_t whiteText[200] = L"White: ";
    wchar_t blackText[200] = L"Black: ";
    
    for (int i = 0; i < state->whiteCapturedCount; i++) {
        wchar_t piece[10] = L"";
        switch (state->whiteCaptured[i]) {
            case 'P': wcscpy(piece, L"♟"); break;
            case 'N': wcscpy(piece, L"♞"); break;
            case 'B': wcscpy(piece, L"♝"); break;
            case 'R': wcscpy(piece, L"♜"); break;
            case 'Q': wcscpy(piece, L"♛"); break;
            case 'K': wcscpy(piece, L"♚"); break;
            default: wcscpy(piece, L"♟");
        }
        wcscat(whiteText, piece);
    }
    
    for (int i = 0; i < state->blackCapturedCount; i++) {
        wchar_t piece[10] = L"";
        switch (state->blackCaptured[i]) {
            case 'p': wcscpy(piece, L"♙"); break;
            case 'n': wcscpy(piece, L"♘"); break;
            case 'b': wcscpy(piece, L"♗"); break;
            case 'r': wcscpy(piece, L"♖"); break;
            case 'q': wcscpy(piece, L"♕"); break;
            case 'k': wcscpy(piece, L"♔"); break;
            default: wcscpy(piece, L"♙");
        }
        wcscat(blackText, piece);
    }
    
    if (g_whiteCapturesLabel) SetWindowText(g_whiteCapturesLabel, whiteText);
    if (g_blackCapturesLabel) SetWindowText(g_blackCapturesLabel, blackText);
}

int IsCheckmate(ChessGameState *state) {
    int kingRow, kingCol;
    FindKing(state, &kingRow, &kingCol, state->currentTurn);
    
    if (kingRow >= 0 && IsInCheck(state, kingRow, kingCol, state->currentTurn)) {
        // Check if any piece can move
        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
                char piece = state->board[row][col];
                if (piece != ' ') {
                    int isOwn = (piece >= 'A' && piece <= 'Z' && state->currentTurn == 0) ||
                                (piece >= 'a' && piece <= 'z' && state->currentTurn == 1);
                    if (isOwn) {
                        int savedRow = state->selectedRow;
                        int savedCol = state->selectedCol;
                        int savedCount = state->validMoveCount;
                        
                        GetValidMoves(state, row, col);
                        if (state->validMoveCount > 0) {
                            state->selectedRow = savedRow;
                            state->selectedCol = savedCol;
                            state->validMoveCount = savedCount;
                            return 0;
                        }
                        
                        state->selectedRow = savedRow;
                        state->selectedCol = savedCol;
                        state->validMoveCount = savedCount;
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}

void FindKing(ChessGameState *state, int *row, int *col, int color) {
    char king = color == 0 ? 'K' : 'k';
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (state->board[r][c] == king) {
                *row = r;
                *col = c;
                return;
            }
        }
    }
    *row = -1;
    *col = -1;
}

int IsInCheck(ChessGameState *state, int row, int col, int color) {
    int enemyColor = 1 - color;
    char enemyKing = enemyColor == 0 ? 'K' : 'k';
    
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            char piece = state->board[r][c];
            if (piece != ' ') {
                int isEnemy = (piece >= 'A' && piece <= 'Z' && enemyColor == 0) ||
                              (piece >= 'a' && piece <= 'z' && enemyColor == 1);
                if (isEnemy) {
                    int savedRow = state->selectedRow;
                    int savedCol = state->selectedCol;
                    int savedCount = state->validMoveCount;
                    
                    GetValidMoves(state, r, c);
                    for (int i = 0; i < state->validMoveCount; i++) {
                        int moveRow = state->validMoves[i] / 8;
                        int moveCol = state->validMoves[i] % 8;
                        if (moveRow == row && moveCol == col) {
                            state->selectedRow = savedRow;
                            state->selectedCol = savedCol;
                            state->validMoveCount = savedCount;
                            return 1;
                        }
                    }
                    
                    state->selectedRow = savedRow;
                    state->selectedCol = savedCol;
                    state->validMoveCount = savedCount;
                }
            }
        }
    }
    return 0;
}

void RobotMove(ChessGameState *state) {
    if (state->gameOver || state->currentTurn != 1) return;
    
    // Simple robot AI - random move with some basic strategy
    srand((unsigned int)time(NULL));
    
    typedef struct {
        int fromRow, fromCol, toRow, toCol, score;
    } Move;
    
    Move moves[100];
    int moveCount = 0;
    
    // Find all possible moves
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            char piece = state->board[row][col];
            if (piece >= 'a' && piece <= 'z') {
                int savedRow = state->selectedRow;
                int savedCol = state->selectedCol;
                int savedCount = state->validMoveCount;
                
                GetValidMoves(state, row, col);
                
                for (int i = 0; i < state->validMoveCount; i++) {
                    int toRow = state->validMoves[i] / 8;
                    int toCol = state->validMoves[i] % 8;
                    char target = state->board[toRow][toCol];
                    
                    int score = 0;
                    if (target != ' ') {
                        // Capture value
                        switch (target) {
                            case 'p': score = 1; break;
                            case 'n': case 'b': score = 3; break;
                            case 'r': score = 5; break;
                            case 'q': score = 9; break;
                            case 'k': score = 100; break;
                        }
                    }
                    // Prefer center squares
                    if (toRow >= 2 && toRow <= 5 && toCol >= 2 && toCol <= 5) {
                        score += 1;
                    }
                    
                    if (moveCount < 100) {
                        moves[moveCount].fromRow = row;
                        moves[moveCount].fromCol = col;
                        moves[moveCount].toRow = toRow;
                        moves[moveCount].toCol = toCol;
                        moves[moveCount].score = score;
                        moveCount++;
                    }
                }
                
                state->selectedRow = savedRow;
                state->selectedCol = savedCol;
                state->validMoveCount = savedCount;
            }
        }
    }
    
    if (moveCount > 0) {
        // Sort by score
        for (int i = 0; i < moveCount - 1; i++) {
            for (int j = i + 1; j < moveCount; j++) {
                if (moves[j].score > moves[i].score) {
                    Move temp = moves[i];
                    moves[i] = moves[j];
                    moves[j] = temp;
                }
            }
        }
        
        // Add some randomness to not always pick best
        int numGood = 1;
        for (int i = 1; i < moveCount && moves[i].score == moves[0].score; i++) {
            numGood++;
        }
        int choice = rand() % numGood;
        
        MovePiece(state, moves[choice].fromRow, moves[choice].fromCol, 
                  moves[choice].toRow, moves[choice].toCol);
    }
}

void UpdateTimerDisplay(ChessGameState *state, HWND hwnd) {
    if (state->gameOver) return;
    
    if (state->currentTurn == 0 && state->whiteTime > 0) {
        state->whiteTime--;
    } else if (state->currentTurn == 1 && state->blackTime > 0) {
        state->blackTime--;
    }
    
    // Update display
    wchar_t whiteTime[20], blackTime[20];
    swprintf(whiteTime, 20, L"%02d:%02d", state->whiteTime / 60, state->whiteTime % 60);
    swprintf(blackTime, 20, L"%02d:%02d", state->blackTime / 60, state->blackTime % 60);
    
    if (g_whiteTimerLabel) SetWindowText(g_whiteTimerLabel, whiteTime);
    if (g_blackTimerLabel) SetWindowText(g_blackTimerLabel, blackTime);
    
    // Check for timeout
    if (state->whiteTime <= 0) {
        state->gameOver = 1;
        MessageBox(hwnd, L"Black wins on time!", L"Game Over", MB_OK);
    } else if (state->blackTime <= 0) {
        state->gameOver = 1;
        MessageBox(hwnd, L"White wins on time!", L"Game Over", MB_OK);
    }
}

void ResetGame(ChessGameState *state) {
    const char initialBoard[8][8] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(state->board, initialBoard, sizeof(initialBoard));
    state->currentTurn = 0;
    state->whiteTime = WHITE_TIME;
    state->blackTime = BLACK_TIME;
    state->gameOver = 0;
    state->selectedRow = -1;
    state->selectedCol = -1;
    state->validMoveCount = 0;
    state->whiteCapturedCount = 0;
    state->blackCapturedCount = 0;
    
    if (g_turnLabel) SetWindowText(g_turnLabel, L"White's Turn");
    UpdateCapturesDisplay(state);
}