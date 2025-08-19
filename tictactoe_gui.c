#include <windows.h>
#include <stdio.h>
#include <math.h>

#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 650
#define BOARD_SIZE 3
#define CELL_SIZE 180
#define BOARD_OFFSET_X 30
#define BOARD_OFFSET_Y 80
#define LINE_WIDTH 4

typedef enum {
    EMPTY = 0,
    PLAYER_X = 1,
    PLAYER_O = 2
} Cell;

typedef struct {
    Cell board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
    int gameOver;
    int winner;
    int winLine[4];
    BOOL animating;
    float animationProgress;
} GameState;

GameState game;
HWND hwnd;
HFONT hFontTitle, hFontStatus;
COLORREF colorBackground = RGB(240, 240, 245);
COLORREF colorBoard = RGB(50, 50, 60);
COLORREF colorX = RGB(66, 184, 131);
COLORREF colorO = RGB(242, 95, 92);
COLORREF colorText = RGB(50, 50, 60);
COLORREF colorWinLine = RGB(255, 204, 0);

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void InitGame();
void DrawBoard(HDC hdc);
void DrawX(HDC hdc, int row, int col, float scale);
void DrawO(HDC hdc, int row, int col, float scale);
void HandleClick(int x, int y);
int CheckWin();
int CheckDraw();
void DrawWinLine(HDC hdc);
void RestartGame();

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "TicTacToeWindow";
    
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = CreateSolidBrush(colorBackground);
    wc.hCursor = LoadCursor(NULL, IDC_HAND);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    
    RegisterClass(&wc);
    
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int windowX = (screenWidth - WINDOW_WIDTH) / 2;
    int windowY = (screenHeight - WINDOW_HEIGHT) / 2;
    
    hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Tic Tac Toe - Windows 11",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        windowX, windowY, WINDOW_WIDTH, WINDOW_HEIGHT,
        NULL,
        NULL,
        hInstance,
        NULL
    );
    
    if (hwnd == NULL) {
        return 0;
    }
    
    hFontTitle = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    
    hFontStatus = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    
    InitGame();
    
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    DeleteObject(hFontTitle);
    DeleteObject(hFontStatus);
    
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            
            RECT rect;
            GetClientRect(hwnd, &rect);
            
            HBRUSH hBrush = CreateSolidBrush(colorBackground);
            FillRect(hdc, &rect, hBrush);
            DeleteObject(hBrush);
            
            SetBkMode(hdc, TRANSPARENT);
            
            SelectObject(hdc, hFontTitle);
            SetTextColor(hdc, colorText);
            
            RECT titleRect = {0, 10, WINDOW_WIDTH, 60};
            DrawText(hdc, "Tic Tac Toe", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            
            DrawBoard(hdc);
            
            for (int i = 0; i < BOARD_SIZE; i++) {
                for (int j = 0; j < BOARD_SIZE; j++) {
                    if (game.board[i][j] == PLAYER_X) {
                        DrawX(hdc, i, j, 1.0f);
                    } else if (game.board[i][j] == PLAYER_O) {
                        DrawO(hdc, i, j, 1.0f);
                    }
                }
            }
            
            if (game.gameOver && game.winner != 0) {
                DrawWinLine(hdc);
            }
            
            SelectObject(hdc, hFontStatus);
            RECT statusRect = {0, WINDOW_HEIGHT - 80, WINDOW_WIDTH, WINDOW_HEIGHT - 30};
            
            char status[100];
            if (game.gameOver) {
                if (game.winner == PLAYER_X) {
                    SetTextColor(hdc, colorX);
                    sprintf(status, "Player X Wins! Click to play again");
                } else if (game.winner == PLAYER_O) {
                    SetTextColor(hdc, colorO);
                    sprintf(status, "Player O Wins! Click to play again");
                } else {
                    SetTextColor(hdc, colorText);
                    sprintf(status, "It's a Draw! Click to play again");
                }
            } else {
                if (game.currentPlayer == PLAYER_X) {
                    SetTextColor(hdc, colorX);
                    sprintf(status, "Player X's Turn");
                } else {
                    SetTextColor(hdc, colorO);
                    sprintf(status, "Player O's Turn");
                }
            }
            
            DrawText(hdc, status, -1, &statusRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            
            EndPaint(hwnd, &ps);
            break;
        }
        
        case WM_LBUTTONDOWN: {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            
            if (game.gameOver) {
                RestartGame();
                InvalidateRect(hwnd, NULL, TRUE);
            } else {
                HandleClick(x, y);
            }
            break;
        }
        
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void InitGame() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game.board[i][j] = EMPTY;
        }
    }
    game.currentPlayer = PLAYER_X;
    game.gameOver = 0;
    game.winner = 0;
    game.animating = FALSE;
    game.animationProgress = 0.0f;
}

void DrawBoard(HDC hdc) {
    HPEN hPen = CreatePen(PS_SOLID, LINE_WIDTH, colorBoard);
    HPEN hOldPen = SelectObject(hdc, hPen);
    
    for (int i = 1; i < BOARD_SIZE; i++) {
        MoveToEx(hdc, BOARD_OFFSET_X + i * CELL_SIZE, BOARD_OFFSET_Y, NULL);
        LineTo(hdc, BOARD_OFFSET_X + i * CELL_SIZE, BOARD_OFFSET_Y + BOARD_SIZE * CELL_SIZE);
        
        MoveToEx(hdc, BOARD_OFFSET_X, BOARD_OFFSET_Y + i * CELL_SIZE, NULL);
        LineTo(hdc, BOARD_OFFSET_X + BOARD_SIZE * CELL_SIZE, BOARD_OFFSET_Y + i * CELL_SIZE);
    }
    
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}

void DrawX(HDC hdc, int row, int col, float scale) {
    int centerX = BOARD_OFFSET_X + col * CELL_SIZE + CELL_SIZE / 2;
    int centerY = BOARD_OFFSET_Y + row * CELL_SIZE + CELL_SIZE / 2;
    int size = (int)(60 * scale);
    
    HPEN hPen = CreatePen(PS_SOLID, (int)(8 * scale), colorX);
    HPEN hOldPen = SelectObject(hdc, hPen);
    
    MoveToEx(hdc, centerX - size, centerY - size, NULL);
    LineTo(hdc, centerX + size, centerY + size);
    
    MoveToEx(hdc, centerX + size, centerY - size, NULL);
    LineTo(hdc, centerX - size, centerY + size);
    
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}

void DrawO(HDC hdc, int row, int col, float scale) {
    int centerX = BOARD_OFFSET_X + col * CELL_SIZE + CELL_SIZE / 2;
    int centerY = BOARD_OFFSET_Y + row * CELL_SIZE + CELL_SIZE / 2;
    int radius = (int)(60 * scale);
    
    HPEN hPen = CreatePen(PS_SOLID, (int)(8 * scale), colorO);
    HPEN hOldPen = SelectObject(hdc, hPen);
    HBRUSH hBrush = GetStockObject(NULL_BRUSH);
    HBRUSH hOldBrush = SelectObject(hdc, hBrush);
    
    Ellipse(hdc, centerX - radius, centerY - radius, centerX + radius, centerY + radius);
    
    SelectObject(hdc, hOldPen);
    SelectObject(hdc, hOldBrush);
    DeleteObject(hPen);
}

void HandleClick(int x, int y) {
    if (x < BOARD_OFFSET_X || x > BOARD_OFFSET_X + BOARD_SIZE * CELL_SIZE ||
        y < BOARD_OFFSET_Y || y > BOARD_OFFSET_Y + BOARD_SIZE * CELL_SIZE) {
        return;
    }
    
    int col = (x - BOARD_OFFSET_X) / CELL_SIZE;
    int row = (y - BOARD_OFFSET_Y) / CELL_SIZE;
    
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return;
    }
    
    if (game.board[row][col] != EMPTY) {
        return;
    }
    
    game.board[row][col] = game.currentPlayer;
    
    if (CheckWin()) {
        game.gameOver = 1;
        game.winner = game.currentPlayer;
    } else if (CheckDraw()) {
        game.gameOver = 1;
        game.winner = 0;
    } else {
        game.currentPlayer = (game.currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
    
    InvalidateRect(hwnd, NULL, TRUE);
}

int CheckWin() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game.board[i][0] != EMPTY &&
            game.board[i][0] == game.board[i][1] &&
            game.board[i][1] == game.board[i][2]) {
            game.winLine[0] = i;
            game.winLine[1] = 0;
            game.winLine[2] = i;
            game.winLine[3] = 2;
            return 1;
        }
    }
    
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (game.board[0][j] != EMPTY &&
            game.board[0][j] == game.board[1][j] &&
            game.board[1][j] == game.board[2][j]) {
            game.winLine[0] = 0;
            game.winLine[1] = j;
            game.winLine[2] = 2;
            game.winLine[3] = j;
            return 1;
        }
    }
    
    if (game.board[0][0] != EMPTY &&
        game.board[0][0] == game.board[1][1] &&
        game.board[1][1] == game.board[2][2]) {
        game.winLine[0] = 0;
        game.winLine[1] = 0;
        game.winLine[2] = 2;
        game.winLine[3] = 2;
        return 1;
    }
    
    if (game.board[0][2] != EMPTY &&
        game.board[0][2] == game.board[1][1] &&
        game.board[1][1] == game.board[2][0]) {
        game.winLine[0] = 0;
        game.winLine[1] = 2;
        game.winLine[2] = 2;
        game.winLine[3] = 0;
        return 1;
    }
    
    return 0;
}

int CheckDraw() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game.board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void DrawWinLine(HDC hdc) {
    int x1 = BOARD_OFFSET_X + game.winLine[1] * CELL_SIZE + CELL_SIZE / 2;
    int y1 = BOARD_OFFSET_Y + game.winLine[0] * CELL_SIZE + CELL_SIZE / 2;
    int x2 = BOARD_OFFSET_X + game.winLine[3] * CELL_SIZE + CELL_SIZE / 2;
    int y2 = BOARD_OFFSET_Y + game.winLine[2] * CELL_SIZE + CELL_SIZE / 2;
    
    HPEN hPen = CreatePen(PS_SOLID, 8, colorWinLine);
    HPEN hOldPen = SelectObject(hdc, hPen);
    
    MoveToEx(hdc, x1, y1, NULL);
    LineTo(hdc, x2, y2);
    
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}

void RestartGame() {
    InitGame();
}