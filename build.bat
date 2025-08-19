@echo off
echo Building Tic Tac Toe...
gcc -Wall -Wextra -O2 -o tictactoe.exe tictactoe.c
if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo Run tictactoe.exe to play the game.
) else (
    echo Build failed!
)
pause