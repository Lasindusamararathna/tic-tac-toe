#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ===== Board Functions =====
char **createBoard(int n) {
    char **board = (char **)malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        board[i] = (char *)malloc(n * sizeof(char));
        for (int j = 0; j < n; j++) {
            board[i][j] = ' ';
        }
    }
    return board;
}

void freeBoard(char **board, int n) {
    for (int i = 0; i < n; i++) free(board[i]);
    free(board);
}

void displayBoard(char **board, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf(" %c ", board[i][j]);
            if (j < n - 1) printf(" | ");
        }
        printf("\n");
        if (i < n - 1) {
            for (int j = 0; j < n; j++) printf("-----");
            printf("\n");
        }
    }
}

int checkWin(char **board, int n, char player) {
    // Check rows
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) if (board[i][j] == player) count++;
        if (count == n) return 1;
    }
    // Check cols
    for (int j = 0; j < n; j++) {
        int count = 0;
        for (int i = 0; i < n; i++) if (board[i][j] == player) count++;
        if (count == n) return 1;
    }
    // Check diagonal
    int count = 0;
    for (int i = 0; i < n; i++) if (board[i][i] == player) count++;
    if (count == n) return 1;
    // Check anti-diagonal
    count = 0;
    for (int i = 0; i < n; i++) if (board[i][n - i - 1] == player) count++;
    if (count == n) return 1;

    return 0;
}

int checkDraw(char **board, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (board[i][j] == ' ') return 0;
    return 1;
}

void logMove(FILE *fp, int row, int col, char player) {
    fprintf(fp, "Player %c -> (%d,%d)\n", player, row, col);
}

//  Computer Move 
void computerMove(char **board, int n, int *row, int *col) {
    do {
        *row = rand() % n;
        *col = rand() % n;
    } while (board[*row][*col] != ' ');
    printf("Computer chose: %d %d\n", *row, *col);
}

// Game Modes 

// Part 1: User vs User 
void userVsUser(int n) {
    char **board = createBoard(n);
    FILE *fp = fopen("tictactoe_log.txt", "w");

    int turn = 0;
    char players[2] = {'X', 'O'};
    int row, col;

    while (1) {
        displayBoard(board, n);
        printf("Player %c, enter row and column (0-%d): ", players[turn], n - 1);
        scanf("%d %d", &row, &col);

        if (row < 0 || row >= n || col < 0 || col >= n || board[row][col] != ' ') {
            printf("Invalid move, try again.\n");
            continue;
        }

        board[row][col] = players[turn];
        logMove(fp, row, col, players[turn]);

        if (checkWin(board, n, players[turn])) {
            displayBoard(board, n);
            printf("Player %c wins!\n", players[turn]);
            break;
        }

        if (checkDraw(board, n)) {
            displayBoard(board, n);
            printf("It's a draw!\n");
            break;
        }
        turn = 1 - turn;
    }

    fclose(fp);
    freeBoard(board, n);
}

//  Part 2: User vs Computer 
void userVsComputer(int n) {
    char **board = createBoard(n);
    FILE *fp = fopen("tictactoe_log.txt", "w");

    int row, col;
    char user = 'X', comp = 'O';

    while (1) {
        displayBoard(board, n);
        // User move
        printf("Player %c, enter row and column (0-%d): ", user, n - 1);
        scanf("%d %d", &row, &col);
        if (row < 0 || row >= n || col < 0 || col >= n || board[row][col] != ' ') {
            printf("Invalid move, try again.\n");
            continue;
        }
        board[row][col] = user;
        logMove(fp, row, col, user);

        if (checkWin(board, n, user)) {
            displayBoard(board, n);
            printf("Player wins!\n");
            break;
        }
        if (checkDraw(board, n)) {
            displayBoard(board, n);
            printf("It's a draw!\n");
            break;
        }

        // Computer move
        computerMove(board, n, &row, &col);
        board[row][col] = comp;
        logMove(fp, row, col, comp);

        if (checkWin(board, n, comp)) {
            displayBoard(board, n);
            printf("Computer wins!\n");
            break;
        }
        if (checkDraw(board, n)) {
            displayBoard(board, n);
            printf("It's a draw!\n");
            break;
        }
    }

    fclose(fp);
    freeBoard(board, n);
}

//  Part 3: Multi-Player (3 Users) 
void multiPlayer(int n) {
    char **board = createBoard(n);
    FILE *fp = fopen("tictactoe_log.txt", "w");

    int turn = 0;
    char players[3] = {'X', 'O', 'Z'};
    int row, col;

    while (1) {
        displayBoard(board, n);
        printf("Player %c, enter row and column (0-%d): ", players[turn], n - 1);
        scanf("%d %d", &row, &col);

        if (row < 0 || row >= n || col < 0 || col >= n || board[row][col] != ' ') {
            printf("Invalid move, try again.\n");
            continue;
        }

        board[row][col] = players[turn];
        logMove(fp, row, col, players[turn]);

        if (checkWin(board, n, players[turn])) {
            displayBoard(board, n);
            printf("Player %c wins!\n", players[turn]);
            break;
        }

        if (checkDraw(board, n)) {
            displayBoard(board, n);
            printf("It's a draw!\n");
            break;
        }
        turn = (turn + 1) % 3; // cycle 0->1->2->0
    }

    fclose(fp);
    freeBoard(board, n);
}

// Main Menu
int main() {
    srand(time(0));
    int n, choice;

    printf("Enter board size (3-10): ");
    scanf("%d", &n);
    if (n < 3 || n > 10) {
        printf("Invalid board size!\n");
        return 0;
    }

    printf("\nChoose Game Mode:\n");
    printf("1. User vs User\n");
    printf("2. User vs Computer\n");
    printf("3. Multi-Player (3 Users)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1) userVsUser(n);
    else if (choice == 2) userVsComputer(n);
    else if (choice == 3) multiPlayer(n);
    else printf("Invalid choice!\n");

    return 0;
}
