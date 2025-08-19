# Tic Tac Toe - C Games for Windows 11

Two versions of Tic Tac Toe written in C for Windows 11:
1. **Console Version** - Colorful text-based game
2. **GUI Version** - Graphical game with mouse support

## Features

### Console Version
- Colorful console interface
- Keyboard input (row/column)
- Cross-platform compatible (Windows and Linux)

### GUI Version (Windows Only)
- Modern Windows 11 interface
- Mouse click controls
- Smooth graphics using Windows GDI
- Visual win line highlighting
- Centered window display
- Custom fonts and colors
- Hover cursor feedback

### Both Versions
- Two-player gameplay
- Win detection for rows, columns, and diagonals
- Draw detection
- Play again option

## Building on Windows

### Console Version

#### Using batch file:
```bash
build.bat
```

#### Direct compilation:
```bash
gcc -o tictactoe.exe tictactoe.c
```

### GUI Version

#### Using batch file:
```bash
build_gui.bat
```

#### Direct compilation:
```bash
gcc -o tictactoe_gui.exe tictactoe_gui.c -lgdi32 -luser32 -mwindows
```

### Cross-compile from Linux

Install MinGW cross-compiler:
```bash
sudo apt-get install mingw-w64
```

Compile console version:
```bash
x86_64-w64-mingw32-gcc -o tictactoe.exe tictactoe.c
```

Compile GUI version:
```bash
x86_64-w64-mingw32-gcc -o tictactoe_gui.exe tictactoe_gui.c -lgdi32 -luser32 -mwindows
```

## Running the Games

### Console Version:
```bash
tictactoe.exe
```

### GUI Version:
```bash
tictactoe_gui.exe
```

## How to Play

### Console Version
1. Enter your move as two numbers: row (1-3) and column (1-3)
   - Example: `2 3` places your mark in row 2, column 3
2. After the game ends, press 'y' to play again or 'n' to exit

### GUI Version
1. Click on any empty square to place your mark
2. The game automatically detects wins and draws
3. Click anywhere after game ends to play again
4. Close the window to exit

## Requirements

- Windows 11 (or any Windows with gcc compiler)
- GCC compiler (MinGW recommended for Windows)
- Windows Console for colored output