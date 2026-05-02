# filepath: c:\Users\PC\Desktop\chess game\build.bat
@echo off
echo Building Chess Game...

:: Compile the C files
gcc -o chess_game.exe main.c menu.c chess.c -lgdi32 -lcomdlg32 -lwinmm

if %errorlevel% neq 0 (
    echo Build failed!
    pause
    exit /b 1
)

echo Build successful! Running chess game...
chess_game.exe
pause