@echo off
echo Building Tic Tac Toe GUI for Windows 11...
gcc -o tictactoe_gui.exe tictactoe_gui.c -lgdi32 -luser32 -mwindows
if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo Run tictactoe_gui.exe to play the graphical version.
) else (
    echo Build failed!
)
pause