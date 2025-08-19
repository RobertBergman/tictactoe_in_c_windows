#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <unistd.h>
    #include <termios.h>
    
    int getch() {
        struct termios oldt, newt;
        int ch;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        ch = getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return ch;
    }
#endif

#define BOARD_SIZE 3
#define EMPTY ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

char board[BOARD_SIZE][BOARD_SIZE];
int currentPlayer;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void setColor(int color) {
    #ifdef _WIN32
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    #else
        switch(color) {
            case 4: printf("\033[0;31m"); break;
            case 7: printf("\033[0m"); break;
            case 10: printf("\033[0;32m"); break;
            case 11: printf("\033[0;36m"); break;
            case 12: printf("\033[0;31m"); break;
            case 14: printf("\033[0;33m"); break;
            default: printf("\033[0m"); break;
        }
    #endif
}

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void displayBoard() {
    clearScreen();
    
    setColor(11);
    printf("\n     TIC TAC TOE\n");
    printf("   ===============\n\n");
    setColor(7);
    
    printf("     1   2   3\n");
    printf("   +---+---+---+\n");
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf(" %d |", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == PLAYER_X) {
                setColor(10);
                printf(" %c ", board[i][j]);
                setColor(7);
            } else if (board[i][j] == PLAYER_O) {
                setColor(12);
                printf(" %c ", board[i][j]);
                setColor(7);
            } else {
                printf(" %c ", board[i][j]);
            }
            printf("|");
        }
        printf("\n   +---+---+---+\n");
    }
    
    printf("\n");
    if (currentPlayer == 1) {
        setColor(10);
        printf(" Player X's turn\n");
    } else {
        setColor(12);
        printf(" Player O's turn\n");
    }
    setColor(7);
}

int checkWin() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY && 
            board[i][0] == board[i][1] && 
            board[i][1] == board[i][2]) {
            return 1;
        }
    }
    
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != EMPTY && 
            board[0][j] == board[1][j] && 
            board[1][j] == board[2][j]) {
            return 1;
        }
    }
    
    if (board[0][0] != EMPTY && 
        board[0][0] == board[1][1] && 
        board[1][1] == board[2][2]) {
        return 1;
    }
    
    if (board[0][2] != EMPTY && 
        board[0][2] == board[1][1] && 
        board[1][1] == board[2][0]) {
        return 1;
    }
    
    return 0;
}

int checkDraw() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

int makeMove(int row, int col) {
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return 0;
    }
    
    if (board[row][col] != EMPTY) {
        return 0;
    }
    
    board[row][col] = (currentPlayer == 1) ? PLAYER_X : PLAYER_O;
    return 1;
}

void displayWinner() {
    clearScreen();
    displayBoard();
    printf("\n");
    
    if (checkWin()) {
        if (currentPlayer == 1) {
            setColor(10);
            printf(" *** PLAYER X WINS! ***\n");
        } else {
            setColor(12);
            printf(" *** PLAYER O WINS! ***\n");
        }
    } else if (checkDraw()) {
        setColor(14);
        printf(" *** IT'S A DRAW! ***\n");
    }
    
    setColor(7);
}

void playGame() {
    int row, col;
    char input[10];
    
    initBoard();
    currentPlayer = 1;
    
    while (1) {
        displayBoard();
        
        printf("\n Enter position (row col): ");
        fgets(input, sizeof(input), stdin);
        
        if (sscanf(input, "%d %d", &row, &col) != 2) {
            setColor(4);
            printf(" Invalid input! Please enter two numbers.\n");
            setColor(7);
            printf(" Press any key to continue...");
            getch();
            continue;
        }
        
        row--;
        col--;
        
        if (!makeMove(row, col)) {
            setColor(4);
            printf(" Invalid move! Try again.\n");
            setColor(7);
            printf(" Press any key to continue...");
            getch();
            continue;
        }
        
        if (checkWin() || checkDraw()) {
            displayWinner();
            break;
        }
        
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }
}

int main() {
    char choice;
    
    #ifdef _WIN32
        SetConsoleTitle("Tic Tac Toe - C Game");
    #endif
    
    do {
        playGame();
        
        printf("\n Do you want to play again? (y/n): ");
        choice = getch();
        printf("%c\n", choice);
        
    } while (choice == 'y' || choice == 'Y');
    
    setColor(11);
    printf("\n Thanks for playing! Goodbye!\n");
    setColor(7);
    
    return 0;
}