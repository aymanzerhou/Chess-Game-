#include <windows.h>
#include "menu.h"
#include "chess.h"

static HWND g_hwndRobotBtn = NULL;
static HWND g_hwndFriendBtn = NULL;

LRESULT CALLBACK MenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            CreateMenuWindow(hwnd);
            break;
            
        case WM_COMMAND:
            if ((HWND)lParam == g_hwndRobotBtn) {
                ShowChessGame(hwnd, 1); // Robot mode
            } else if ((HWND)lParam == g_hwndFriendBtn) {
                ShowChessGame(hwnd, 2); // Friend mode
            }
            break;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void CreateMenuWindow(HWND hwnd) {
    // Title
    HWND hwndTitle = CreateWindow(
        "STATIC",
        "♚ CHESS GAME ♔",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        150, 50, 500, 60,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(hwndTitle, WM_SETFONT, (WPARAM)CreateFont(48, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Georgia", 0), 0);
    
    // Subtitle
    HWND hwndSubtitle = CreateWindow(
        "STATIC",
        "Choose Your Opponent",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        250, 120, 300, 30,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(hwndSubtitle, WM_SETFONT, (WPARAM)CreateFont(18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    // Robot button
    g_hwndRobotBtn = CreateWindow(
        "BUTTON",
        "🤖 Play vs Robot",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | BS_CENTER,
        250, 200, 300, 60,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_hwndRobotBtn, WM_SETFONT, (WPARAM)CreateFont(20, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    // Friend button
    g_hwndFriendBtn = CreateWindow(
        "BUTTON",
        "👥 Play vs Friend",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | BS_CENTER,
        250, 280, 300, 60,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(g_hwndFriendBtn, WM_SETFONT, (WPARAM)CreateFont(20, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
    
    // Version info
    HWND hwndVersion = CreateWindow(
        "STATIC",
        "v1.0 - Professional Chess (C)",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        300, 500, 200, 20,
        hwnd, NULL, NULL, NULL
    );
    SendMessage(hwndVersion, WM_SETFONT, (WPARAM)CreateFont(12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Arial", 0), 0);
}