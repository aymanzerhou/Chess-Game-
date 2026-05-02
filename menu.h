#ifndef MENU_H
#define MENU_H

#include <windows.h>

LRESULT CALLBACK MenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void ShowChessGame(HWND parentHwnd, int gameMode);

#endif